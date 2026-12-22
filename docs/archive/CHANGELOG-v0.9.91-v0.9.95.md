# Tk v0.9.91–v0.9.95

## Release-gate work

- Added `tests/frontend_contract.tk` as a cross-table regression oracle.
- Checked all 22 stable operator IDs, keyword/operator/punctuation token classes, all 10 punctuation IDs, and the 12 precedence levels.
- Added the test to both `make test` and `make test-native`.
- Added `docs/V1.0-RELEASE-GATE.md` with the required 1.0 feature matrix, mandatory release checks, and prioritized work order.
- Updated `project/status.tks` to report version 0.9.95 and `V1_RELEASE_READY=false`.

## Verification

- Linux x86-64: `make test` PASS.
- Linux x86-64: `make test-native` PASS.
- New contract test: interpreter PASS and generated-native executable PASS.
- Windows/MSYS2: not tested.

## Scope and limitations

This batch improves regression protection and release governance. It does not integrate the Tk-written scanner with the active parser, add indexed arrays or dynamic storage, implement the full 1.0 type system, add IR, or replace the C bootstrap/native backend. The 1.0 release gate remains NOT READY. The test is intentionally a standalone consistency oracle, not a claim of end-to-end compiler support.
