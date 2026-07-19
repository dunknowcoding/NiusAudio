# Contributing

NiusAudio accepts module drivers, board-family transports, examples, tests,
and documentation improvements.

## Module-driver checklist

1. Identify the chip and electrical interface; do not create a new driver only
   for a storefront title.
2. Put the driver under `src/modules/<module>/`.
3. Keep sample paths allocation-free and report partial reads or writes.
4. Make pin direction explicit from the module’s point of view (`DIN` enters
   the module, `DOUT` leaves it).
5. Add one minimal example and document the wiring labels.
6. Run strict Arduino lint and compile the relevant architecture.
7. Describe evidence accurately: compilation, device response, playback,
   capture, and recovery are different checks.

Generated builds, logs, local port names, machine paths, and bench automation
do not belong in commits.

## Local checks

```sh
arduino-lint --compliance strict --library-manager submit
arduino-cli compile --fqbn arduino:avr:uno --library . examples/BasicInfo
arduino-cli compile --fqbn esp32:esp32:esp32s3 --library . examples/WeAct_es8311_adv
arduino-cli compile --fqbn esp32:esp32:esp32s3 --library . examples/generic_i2s_output
arduino-cli compile --fqbn esp32:esp32:esp32s3 --library . examples/generic_i2s_input
```

## License

Contributions are accepted under the repository’s PolyForm Noncommercial
1.0.0 license.
