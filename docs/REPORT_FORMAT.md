# Diagnostic report format

VirtuaLuma emits a JSON object with a stable, documented shape. The JSON
Schema in [schemas/diagnostic-report.schema.json](../schemas/diagnostic-report.schema.json)
is the normative definition; [examples/standalone-report.json](../examples/standalone-report.json)
shows the current standalone output.

## Status meanings

- `pass`: the named check was actually performed and passed.
- `fail`: the named check was performed and failed.
- `not-tested`: the check could not be performed in this runtime. This is
  not a failure and must not be presented as a compatibility defect.

## Integration rules

- A standalone build must report `integration: not-connected`.
- Empty service data means no service registry was available; it does not
  mean the emulated system has no services.
- A service may be reported as available only when the in-process adapter
  has observed it in the running emulator.
- Reports must not include process memory, account data, keys, or other
  private user data.

Consumers should tolerate new check IDs in future schema revisions while
continuing to validate the required top-level fields.
