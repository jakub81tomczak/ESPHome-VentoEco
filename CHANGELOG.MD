# Changelog

All notable changes to this project are documented in this file.

## 1.1.1

- Replaced the one-shot recursive fan-failure script with a continuous one-second interval check.
- Added feedback-running and grace-period state:
  - feedback is ignored while power is off;
  - feedback is ignored during recirculation break phases;
  - a 10-second grace period is applied after power-on and fan-direction phase changes.
- Added debounce for fan failure: three consecutive invalid pulse-meter samples are required before fault reporting and automatic shutdown.
- Added handling for missing/non-numeric fan pulse values as invalid feedback.
- Reset fan-failure debounce state when power or recirculation operation changes.
- Adjusted Speed 1 duty-cycle limits and default (minimum range is based on experiments with real hardware):
  - range: 55-65%;
  - default: 55%.
- Adjusted Speed 5 duty-cycle limits and default (maximum range is based on experiments with real hardware):
  - range: 76-84%;
  - default: 84%.
- Support for static IP configuration through `source/secrets.yaml`.

## Hardware and schematic additions

- Added a preliminary KiCad schematic under `hardware/VentoEco-driver/`.
