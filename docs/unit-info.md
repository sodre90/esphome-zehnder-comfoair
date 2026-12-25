# Optional unit information

Include `packages/unit_info.yml` **together with** `packages/active_errors.yml`, which compiles in the
RMI layer and routes the unit's replies to it. It adds three diagnostic text sensors:

- **Unit Firmware Version**, for example `R1.10.0`. This is the ventilation unit's own firmware, not the
  ESP32's.
- **Unit Model**, for example `ComfoAir Q450 B R RF ST Quality`.
- **Unit Serial Number**.

They are read 20 s after boot and then every hour with one RMI request, `02 01 01 01 13 04 06 08`: a GET of
properties `0x04`, `0x06` and `0x08` of the NODE unit. It changes no setting. A reply that does not have
exactly that layout is ignored and the entities keep their last value.

The version is decoded like `version_decode()` in
[aiocomfoconnect](https://github.com/michaelarnauts/aiocomfoconnect). On R1.4.0 the error IDs from 70
up have another meaning than in the descriptions of [`active-errors.md`](active-errors.md), and aiocomfoconnect
treats older versions the same way, so check the version before relying on those descriptions.
