# Kindcoin Core v13.3.4

Kindcoin Core v13.3.4 is a small follow-up to v13.3.3 that improves how
optional market pricing responds when a price provider limits requests.

## Release Summary

| | v13.3.4 |
| --- | --- |
| Update type | Market pricing request maintenance |
| Network compatibility | Compatible with v13.3.3 |
| Reindex required | No |
| Wallet migration required | No |
| Consensus changes | None |

## What Changed

- Price requests respect HTTP 429 responses and the provider's `Retry-After`
  delay, including both seconds and date formats.
- Repeated rate limits increase the retry delay when the header is absent or
  invalid. Provider cooldowns are shared across open wallet overviews and
  remembered across restarts.
- Existing price freshness and identity checks are preserved. A still-fresh
  cached price is identified as cached; expired prices stay hidden.
- The display improvements from v13.3.3 remain included. This follow-up does
  not change accounts, balances, wallet files, or network consensus.

## Upgrade

1. Close the previous Kindcoin Core wallet cleanly.
2. Keep a secure backup of `wallet.dat`.
3. Replace the application files with the v13.3.4 package for your platform.
4. Start Kindcoin Core normally.

No reindex or wallet migration is required. Do not replace or delete your
existing `wallet.dat`.

## Verify Downloads

Compare downloaded packages with `SHA256SUMS.txt` from the same GitHub release
before installing or distributing them. The branding archive includes its own
`SHA256SUMS.txt`. Linux GUI runtime requirements are in `README-LINUX.txt`.
