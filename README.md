<div align="center">
  <img src="doc/img/kindcoin-core.png" alt="Kindcoin Core" width="156">
  <h1>Kindcoin Core</h1>
  <p><strong>Kindness-powered, open-source digital currency.</strong></p>
  <p>
    <a href="https://kindcoin.cc/">Website</a> &bull;
    <a href="https://github.com/kindcoincore/kindcoin/releases/latest">Wallets</a> &bull;
    <a href="https://explorer.kindcoin.cc/">Explorer</a> &bull;
    <a href="https://discord.gg/Mcxs3ABbMz">Discord</a>
  </p>
</div>

Kindcoin is an open-source peer-to-peer digital currency built around
kindness, community, and hybrid proof-of-work/proof-of-stake security.
Kindcoin Core provides the full desktop wallet, node, RPC interface, and
command-line tools for the KCCC network.

## Network at a Glance

| | Kindcoin mainnet |
| --- | --- |
| Ticker | `KCCC` |
| Consensus | Hybrid PoW and PoS |
| Target block time | 5 minutes |
| P2P port | `21538` |
| RPC port | `21537` |
| Current wallet | `v13.3.4` |
| License | MIT |

## Get Kindcoin Core

Official Windows and Linux packages are published on the
[releases page](https://github.com/kindcoincore/kindcoin/releases/latest).
Release downloads include SHA-256 checksums so packages can be verified before
use.

Before upgrading, close the previous wallet cleanly and keep a secure backup
of `wallet.dat`. Official release notes describe any version-specific steps.

## Participate in the Network

- **Run a node:** Keep Kindcoin Core online to validate and relay blocks and
  transactions.
- **Stake KCCC:** Unlock an encrypted wallet for staking to participate in
  proof-of-stake block production.
- **Mine KCCC:** Connect compatible mining software or pool infrastructure to
  the proof-of-work network.
- **Contribute:** Test releases, report reproducible issues, review changes,
  and help other community members.

## Build from Source

Platform build instructions and dependency guidance are maintained in the
[`doc`](doc) and [`depends`](depends) directories. Tagged releases are the
recommended source points for production builds; the development branch may
contain work that has not yet shipped in an official wallet.

Useful references:

- [Unix build notes](doc/build-unix.md)
- [Windows build notes](doc/build-windows.md)
- [Contribution guide](CONTRIBUTING.md)
- [Change log](CHANGELOG.md)

## Security and Support

Never share wallet private keys, seed material, passwords, or `wallet.dat`.
Use the [Kindcoin community](https://discord.gg/Mcxs3ABbMz) for general support
and the [issue tracker](https://github.com/kindcoincore/kindcoin/issues) for
clear, reproducible software problems.

## License

Kindcoin Core is distributed under the MIT License. See [COPYING](COPYING) for
the complete license text.

## Wallet display and pricing

- Synchronization uses validated block counts, measured speed, bounded estimates,
  and explicit waiting states.
- Optional dark theme in Settings, applied on the next launch.
- Optional CoinPaprika pricing provides the coin price, a local wallet-value
  estimate, and current-price estimates alongside transactions.
- Supported display currencies are USD, GBP, EUR, CAD, AUD, JPY, INR, and BRL.
  Estimates use the current price, not the transaction-time price; staking
  estimates cover rewards only, excluding returned principal.
- Still-fresh cached quotes are marked cached. Pricing is hidden when a fresh
  quote is unavailable. Provider rate limits and `Retry-After` delays are respected.
- No wallet addresses or balances are sent to price providers. Market estimates
  can be disabled in Settings; display-currency changes take effect after restart.
- No changes to protocol, consensus, staking rewards, balances, or wallet data.

Linux x86_64 desktop packages include the Qt GUI and command-line tools. They
target Ubuntu22.04-compatible desktop systems (glibc2.35, Qt5); consult the bundled
README-LINUX.txt for runtime packages and launch instructions. They are not
universal AppImages or ARM builds. Existing wallet data does not need migration.

See the [latest release notes](https://github.com/kindcoincore/kindcoin/releases/latest)
for maintenance changes and upgrade instructions.
