// Copyright (c) 2011-2015 The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <qt/walletmarket.h>
#include <qt/walletamountdelegate.h>
#include <QApplication>
#include <QToolButton>
#include <QDynamicPropertyChangeEvent>
#include <QSettings>
#include <chainparams.h>
#include "overviewpage.h"
#include "ui_overviewpage.h"

#include "bitcoinunits.h"
#include "clientmodel.h"
#include "guiconstants.h"
#include "guiutil.h"
#include "optionsmodel.h"
#include "platformstyle.h"
#include "transactionfilterproxy.h"
#include "transactiontablemodel.h"
#include "walletmodel.h"

#include <QAbstractItemDelegate>
#include <QPainter>

#define DECORATION_SIZE 54
#define NUM_ITEMS 5

class TxViewDelegate : public QAbstractItemDelegate
{
    Q_OBJECT
public:
    TxViewDelegate(const PlatformStyle *_platformStyle, QObject *parent=nullptr):
        QAbstractItemDelegate(parent), unit(BitcoinUnits::BTC),
        platformStyle(_platformStyle)
    {

    }

    inline void paint(QPainter *painter, const QStyleOptionViewItem &option,
                      const QModelIndex &index ) const
    {
        painter->save();

        QIcon icon = qvariant_cast<QIcon>(index.data(TransactionTableModel::RawDecorationRole));
        QRect mainRect = option.rect;
        QRect decorationRect(mainRect.topLeft(), QSize(DECORATION_SIZE, DECORATION_SIZE));
        int xspace = DECORATION_SIZE + 8;
        int ypad = 6;
        int halfheight = (mainRect.height() - 2*ypad)/2;
        icon = platformStyle->SingleColorIcon(icon);
        icon.paint(painter, decorationRect);

        QDateTime date = index.data(TransactionTableModel::DateRole).toDateTime();
        QString address = index.data(Qt::DisplayRole).toString();
        qint64 amount = index.data(TransactionTableModel::AmountRole).toLongLong();
        bool confirmed = index.data(TransactionTableModel::ConfirmedRole).toBool();
        QVariant value = index.data(Qt::ForegroundRole);
        QColor foreground = option.palette.color(QPalette::Text);
        if(value.canConvert<QBrush>())
        {
            QBrush brush = qvariant_cast<QBrush>(value);
            foreground = brush.color();
        }

        const QColor addressColor = foreground;

        if(amount < 0)
        {
            foreground = COLOR_NEGATIVE;
        }
        else if(!confirmed)
        {
            foreground = COLOR_UNCONFIRMED;
        }
        else
        {
            foreground = option.palette.color(QPalette::Text);
        }
        painter->setPen(foreground);
        QString amountText = BitcoinUnits::formatWithUnit(unit, amount, true, BitcoinUnits::separatorAlways);
        if(!confirmed)
        {
            amountText = QString("[") + amountText + QString("]");
        }
        QIcon watchIcon;
        if (index.data(TransactionTableModel::WatchonlyRole).toBool())
            watchIcon = platformStyle->TextColorIcon(qvariant_cast<QIcon>(index.data(TransactionTableModel::WatchonlyDecorationRole)));
        const QRect content(mainRect.left()+xspace,mainRect.top()+ypad,mainRect.width()-xspace,2*halfheight);
        WalletAmounts::paintRecent(painter,content,option.font,option.palette,amountText,
            index.data(TransactionTableModel::CurrentCashEstimateRole).toString(),GUIUtil::dateTimeStr(date),address,foreground,addressColor,watchIcon);

        painter->restore();
    }

    inline QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
    {
        return QSize(DECORATION_SIZE, DECORATION_SIZE);
    }

    int unit;
    const PlatformStyle *platformStyle;

};
#include "overviewpage.moc"

OverviewPage::OverviewPage(const PlatformStyle *platformStyle, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::OverviewPage),
    clientModel(0),
    walletModel(0),
    currentBalance(-1),
    currentUnconfirmedBalance(-1),
    currentImmatureBalance(-1),
    currentStake(-1),
    currentWatchOnlyBalance(-1),
    currentWatchUnconfBalance(-1),
    currentWatchImmatureBalance(-1),
    currentWatchOnlyStake(-1),
    currentDonationPercentage(0),
    txdelegate(new TxViewDelegate(platformStyle, this))
{
    ui->setupUi(this);
    QLabel *unitQuote = new QLabel(this);
    unitQuote->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    unitQuote->setProperty("walletHint", true);
    unitQuote->setWordWrap(true);
    QLabel *fiatTotal = new QLabel(this);
    fiatTotal->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    fiatTotal->setProperty("walletHint", true);
    fiatTotal->setWordWrap(true);
    QPalette hintPalette = unitQuote->palette();
    hintPalette.setColor(QPalette::WindowText, hintPalette.color(QPalette::Window).lightness() < 128 ? QColor("#b5bac1") : QColor("#626b77"));
    unitQuote->setPalette(hintPalette);
    fiatTotal->setPalette(hintPalette);
    ui->topLayout->insertWidget(1, unitQuote);
    ui->gridLayout->addWidget(fiatTotal, 7, 0, 1, 2);
    marketDisplay = new WalletMarket::Display(unitQuote, fiatTotal, true, QUrl("https://api.coinpaprika.com/v1/tickers/kccc-kindcoin"), "kccc-kindcoin", "KCCC", this);
    if (!qApp->property("walletOverviewPrivacy").isValid())
        qApp->setProperty("walletOverviewPrivacy", QSettings().value("walletOverviewPrivacy", false).toBool());
    privacyButton = new QToolButton(this);
    privacyButton->setObjectName("overviewPrivacyButton");
    privacyButton->setCheckable(true);
    privacyButton->setChecked(qApp->property("walletOverviewPrivacy").toBool());
    privacyButton->setAutoRaise(true);
    privacyButton->setIconSize(QSize(20,20));
    QIcon privacyIcon = platformStyle->SingleColorIcon(":/icons/eye");
    privacyIcon.addPixmap(platformStyle->SingleColorIcon(":/icons/eye_minus").pixmap(QSize(20,20)), QIcon::Normal, QIcon::On);
    privacyButton->setIcon(privacyIcon);
    ui->horizontalLayout_4->addWidget(privacyButton);
    privacyNotice = new QLabel(tr("Overview balances and recent activity hidden"), this);
    privacyNotice->setObjectName("overviewPrivacyNotice");
    privacyNotice->setAlignment(Qt::AlignCenter);
    privacyNotice->setWordWrap(true);
    ui->verticalLayout->addWidget(privacyNotice);
    qApp->installEventFilter(this);
    connect(privacyButton, &QToolButton::toggled, this, [](bool hidden) {
        QSettings().setValue("walletOverviewPrivacy", hidden);
        qApp->setProperty("walletOverviewPrivacy", hidden);
    });


    // use a SingleColorIcon for the "out of sync warning" icon
    QIcon icon = platformStyle->SingleColorIcon(":/icons/warning");
    icon.addPixmap(icon.pixmap(QSize(64,64), QIcon::Normal), QIcon::Disabled); // also set the disabled icon because we are using a disabled QPushButton to work around missing HiDPI support of QLabel (https://bugreports.qt.io/browse/QTBUG-42503)
    ui->labelTransactionsStatus->setIcon(icon);
    ui->labelWalletStatus->setIcon(icon);

    // Recent transactions
    ui->listTransactions->setItemDelegate(txdelegate);
    ui->listTransactions->setIconSize(QSize(DECORATION_SIZE, DECORATION_SIZE));
    ui->listTransactions->setMinimumHeight(NUM_ITEMS * (DECORATION_SIZE + 2));
    ui->listTransactions->setAttribute(Qt::WA_MacShowFocusRect, false);

    connect(ui->listTransactions, SIGNAL(clicked(QModelIndex)), this, SLOT(handleTransactionClicked(QModelIndex)));

    // start with displaying the "out of sync" warnings
    showOutOfSyncWarning(true);
    connect(ui->labelWalletStatus, SIGNAL(clicked()), this, SLOT(handleOutOfSyncWarningClicks()));
    connect(ui->labelTransactionsStatus, SIGNAL(clicked()), this, SLOT(handleOutOfSyncWarningClicks()));
    applyPrivacy();
}

void OverviewPage::applyPrivacy()
{
    const bool hidden = qApp->property("walletOverviewPrivacy").toBool();
    const bool blocked = privacyButton->blockSignals(true);
    privacyButton->setChecked(hidden);
    privacyButton->blockSignals(blocked);
    const QString action = hidden ? tr("Show overview balances") : tr("Hide overview balances");
    privacyButton->setAccessibleName(action);
    privacyButton->setToolTip(action + "\n" + tr("Hides balances, cash estimates and recent activity on the Overview only. Other pages and notifications remain visible."));
    marketDisplay->setPrivacy(hidden);
    ui->listTransactions->setVisible(!hidden);
    privacyNotice->setMinimumHeight(ui->listTransactions->minimumHeight());
    privacyNotice->setVisible(hidden);
    if (hidden) {
        for (const char *name : {"labelBalance", "labelUnconfirmed", "labelImmature", "labelStake", "labelTotal", "labelWatchAvailable", "labelWatchPending", "labelWatchImmature", "labelWatchStake", "labelWatchTotal", "labelDonations"}) {
            if (QLabel *label = findChild<QLabel*>(QLatin1String(name))) label->setText(QString(6, QChar(0x2022)));
        }
    }
}

bool OverviewPage::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == qApp && event->type() == QEvent::DynamicPropertyChange &&
        static_cast<QDynamicPropertyChangeEvent*>(event)->propertyName() == "walletOverviewPrivacy") {
        updateDisplayUnit();
        applyPrivacy();
    }
    return QWidget::eventFilter(watched, event);
}

void OverviewPage::handleTransactionClicked(const QModelIndex &index)
{
    if(filter)
        Q_EMIT transactionClicked(filter->mapToSource(index));
}

void OverviewPage::handleOutOfSyncWarningClicks()
{
    Q_EMIT outOfSyncWarningClicked();
}

OverviewPage::~OverviewPage()
{
    qApp->removeEventFilter(this);
    delete ui;
}

void OverviewPage::setBalance(const CAmount& balance, const CAmount& unconfirmedBalance, const CAmount& immatureBalance, const CAmount& stake, const CAmount& watchOnlyBalance, const CAmount& watchUnconfBalance, const CAmount& watchImmatureBalance, const CAmount& watchOnlyStake, const unsigned int& nDonationPercentage)
{
    int unit = walletModel->getOptionsModel()->getDisplayUnit();
    currentBalance = balance;
    marketDisplay->setBalance({balance, unconfirmedBalance, immatureBalance, stake});
    currentUnconfirmedBalance = unconfirmedBalance;
    currentImmatureBalance = immatureBalance;
    currentStake = stake;
    currentWatchOnlyBalance = watchOnlyBalance;
    currentWatchUnconfBalance = watchUnconfBalance;
    currentWatchImmatureBalance = watchImmatureBalance;
    currentWatchOnlyStake = watchOnlyStake;
    currentDonationPercentage = nDonationPercentage;
    ui->labelBalance->setText(BitcoinUnits::formatWithUnit(unit, balance, false, BitcoinUnits::separatorAlways));
    ui->labelUnconfirmed->setText(BitcoinUnits::formatWithUnit(unit, unconfirmedBalance, false, BitcoinUnits::separatorAlways));
    ui->labelImmature->setText(BitcoinUnits::formatWithUnit(unit, immatureBalance, false, BitcoinUnits::separatorAlways));
    ui->labelStake->setText(BitcoinUnits::formatWithUnit(unit, stake, false, BitcoinUnits::separatorAlways));
    ui->labelTotal->setText(BitcoinUnits::formatWithUnit(unit, balance + unconfirmedBalance + immatureBalance + stake, false, BitcoinUnits::separatorAlways));
    ui->labelWatchAvailable->setText(BitcoinUnits::formatWithUnit(unit, watchOnlyBalance, false, BitcoinUnits::separatorAlways));
    ui->labelWatchPending->setText(BitcoinUnits::formatWithUnit(unit, watchUnconfBalance, false, BitcoinUnits::separatorAlways));
    ui->labelWatchImmature->setText(BitcoinUnits::formatWithUnit(unit, watchImmatureBalance, false, BitcoinUnits::separatorAlways));
    ui->labelWatchStake->setText(BitcoinUnits::formatWithUnit(unit, watchOnlyStake, false, BitcoinUnits::separatorAlways));
    ui->labelWatchTotal->setText(BitcoinUnits::formatWithUnit(unit, watchOnlyBalance + watchUnconfBalance + watchImmatureBalance + watchOnlyStake, false, BitcoinUnits::separatorAlways));
    ui->labelDonations->setText((QString::number(currentDonationPercentage) + "% of stake rewards"));

    // only show immature (newly mined) balance if it's non-zero, so as not to complicate things
    // for the non-mining users
    bool showImmature = immatureBalance != 0;
    bool showStake = stake != 0;
    bool showWatchOnlyImmature = watchImmatureBalance != 0;
    bool showWatchOnlyStake = watchOnlyStake != 0;
    bool showDonations = nDonationPercentage != 0;

    // for symmetry reasons also show immature label when the watch-only one is shown
    ui->labelImmature->setVisible(showImmature || showWatchOnlyImmature);
    ui->labelImmatureText->setVisible(showImmature || showWatchOnlyImmature);
    ui->labelWatchImmature->setVisible(showWatchOnlyImmature); // show watch-only immature balance
    ui->labelStake->setVisible(showStake || showWatchOnlyStake);
    ui->labelStakeText->setVisible(showStake || showWatchOnlyStake);
    ui->labelWatchStake->setVisible(showWatchOnlyStake); // show watch-only stake balance
    ui->labelDonations->setVisible(showDonations);
    ui->labelDonationsText->setVisible(showDonations);
    applyPrivacy();
}

// show/hide watch-only labels
void OverviewPage::updateWatchOnlyLabels(bool showWatchOnly)
{
    ui->labelSpendable->setVisible(showWatchOnly);      // show spendable label (only when watch-only is active)
    ui->labelWatchonly->setVisible(showWatchOnly);      // show watch-only label
    ui->lineWatchBalance->setVisible(showWatchOnly);    // show watch-only balance separator line
    ui->labelWatchAvailable->setVisible(showWatchOnly); // show watch-only available balance
    ui->labelWatchPending->setVisible(showWatchOnly);   // show watch-only pending balance
    ui->labelWatchTotal->setVisible(showWatchOnly);     // show watch-only total balance

    if (!showWatchOnly)
    {
        ui->labelWatchImmature->hide();
        ui->labelWatchStake->hide();
    }
}

void OverviewPage::setClientModel(ClientModel *model)
{
    if (model && model->getOptionsModel()) {
        QNetworkProxy proxy;
        model->getOptionsModel()->getProxySettings(proxy);
        marketDisplay->start(proxy, Params().NetworkIDString() == "main");
    }
    this->clientModel = model;
    if(model)
    {
        // Show warning if this is a prerelease version
        connect(model, SIGNAL(alertsChanged(QString)), this, SLOT(updateAlerts(QString)));
        updateAlerts(model->getStatusBarWarnings());
    }
}

void OverviewPage::setWalletModel(WalletModel *model)
{
    this->walletModel = model;
    if (model) model->getTransactionTableModel()->setMarketDisplay(marketDisplay);
    if(model && model->getOptionsModel())
    {
        // Set up transaction list
        filter.reset(new TransactionFilterProxy());
        filter->setSourceModel(model->getTransactionTableModel());
        filter->setLimit(NUM_ITEMS);
        filter->setDynamicSortFilter(true);
        filter->setSortRole(Qt::EditRole);
        filter->setShowInactive(false);
        filter->sort(TransactionTableModel::Date, Qt::DescendingOrder);

        ui->listTransactions->setModel(filter.get());
        ui->listTransactions->setModelColumn(TransactionTableModel::ToAddress);

        // Keep up to date with wallet
        setBalance(model->getBalance(), model->getUnconfirmedBalance(), model->getImmatureBalance(), model->getStake(),
                           model->getWatchBalance(), model->getWatchUnconfirmedBalance(), model->getWatchImmatureBalance(), model->getWatchStake(),
                           model->getDonationPercentage());
        connect(model, SIGNAL(balanceChanged(CAmount,CAmount,CAmount,CAmount,CAmount,CAmount,CAmount,CAmount,unsigned int)), this, SLOT(setBalance(CAmount,CAmount,CAmount,CAmount,CAmount,CAmount,CAmount,CAmount,unsigned int)));

        connect(model->getOptionsModel(), SIGNAL(displayUnitChanged(int)), this, SLOT(updateDisplayUnit()));

        updateWatchOnlyLabels(model->haveWatchOnly());
        connect(model, SIGNAL(notifyWatchonlyChanged(bool)), this, SLOT(updateWatchOnlyLabels(bool)));
    }

    // update the display unit, to not use the default ("BTC")
    updateDisplayUnit();
}

void OverviewPage::updateDisplayUnit()
{
    if(walletModel && walletModel->getOptionsModel())
    {
        if(currentBalance != -1)
        	 setBalance(currentBalance, currentUnconfirmedBalance, currentImmatureBalance, currentStake,
        	 currentWatchOnlyBalance, currentWatchUnconfBalance, currentWatchImmatureBalance, currentWatchOnlyStake,
             currentDonationPercentage);

        // Update txdelegate->unit with the current unit
        txdelegate->unit = walletModel->getOptionsModel()->getDisplayUnit();

        ui->listTransactions->update();
    }
}

void OverviewPage::updateAlerts(const QString &warnings)
{
    this->ui->labelAlerts->setVisible(!warnings.isEmpty());
    this->ui->labelAlerts->setText(warnings);
}

void OverviewPage::showOutOfSyncWarning(bool fShow)
{
    ui->labelWalletStatus->setVisible(fShow);
    ui->labelTransactionsStatus->setVisible(fShow);
}
