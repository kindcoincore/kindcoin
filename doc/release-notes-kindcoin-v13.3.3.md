# Kindcoin Core v13.3.3

Kindcoin Core v13.3.3 improves synchronization feedback, adds an optional dark
theme and Overview privacy controls, and introduces current-price estimates.

## Release Summary

| | v13.3.3 |
| --- | --- |
| Update type | Wallet display and usability maintenance |
| Network compatibility | Compatible with v13.3.2 |
| Reindex required | No |
| Wallet migration required | No |
| Consensus changes | None |

## What Changed

- Synchronization shows block and header progress, measured download speed, and
  time estimates when enough information is available. Waiting states are
  explicit, and peer status refreshes as connections change.
- An optional dark theme includes the startup splash and synchronization overlay,
  with a matching Windows title bar where supported. Navigation buttons retain
  consistent spacing. Theme changes take effect after a normal restart.
- Current KCCC pricing and an estimated wallet total are available on Overview.
  Supported display currencies are USD, GBP, EUR, CAD, AUD, JPY, INR, and BRL;
  currency changes take effect after a restart.
- Recent transactions and the Transactions page can show a smaller current-price
  estimate after the coin amount and ticker. Transaction details explain the
  quote time and that estimates use the current price, not a historical price.
  Staking estimates cover the reward only, excluding returned principal.
- Pricing remains hidden without a fresh quote. Still-fresh cached quotes are
  identified as cached; expired quotes disappear. Estimates also yield to coin
  amounts when a transaction row is too narrow. Coin sorting, copying, and CSV
  exports remain unchanged.
- The Overview privacy toggle hides balances and recent activity, and suppresses
  inline cash estimates. Its choice is remembered across restarts and shared
  across open wallet overviews. Coin amounts on other pages, transaction details,
  and notifications remain visible.
- Proof-of-stake rewards are labeled `Staked`; proof-of-work rewards retain
  `Mined`. This is a display change and does not alter transaction types on chain.
- The Linux x86_64 package now includes the Qt desktop wallet alongside the
  command-line tools. It targets Ubuntu 22.04-compatible systems with glibc 2.35
  and Qt5 shared libraries; see the included `README-LINUX.txt`.

This update does not change consensus rules, the network protocol, staking rewards,
addresses, balances, or wallet files.

## Upgrade

1. Close the previous Kindcoin Core wallet cleanly.
2. Keep a secure backup of `wallet.dat`.
3. Replace the previous application files with the v13.3.3 package for your
   platform.
4. Start Kindcoin Core normally.

No reindex or wallet migration is required. Do not replace or delete your
existing `wallet.dat`.

## Verify Downloads

Compare downloaded packages with `SHA256SUMS.txt` from the same GitHub release
before installing or distributing them.

The branding archive contains its own `SHA256SUMS.txt` for verifying individual
artwork files.
