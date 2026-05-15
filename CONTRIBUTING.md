# Workflow

One branch per milestone, named `feat/milestone-<n>-<topic>`.

1. Branch off main at the start of the milestone.
2. Commit as you go during the session. Conventional Commits:
   `type(scope): description` where type is feat/fix/refactor/docs/chore/test/build
   and scope is led/lcd/encoder/adc/spi/transceiver/mioty/app/cmake.
3. When the supervisor signs the milestone off, merge into main with --no-ff and
   tag the release (vMAJOR.MINOR.PATCH).
4. Always run `cmake ..` after any CMakeLists.txt change, then `make`.

Lab files provided by the chair (rfm69c, TsUnb) are never modified or renamed.
