# Module IDs come from each Module's position in a linker section

`TRACE_MODULE_REGISTER(name)` defines a global descriptor `trace_module_<name>` in a dedicated linker section, and the Module's ID is that descriptor's index within the section. This follows Zephyr's (and Nordic's) approach: no one tracks IDs by hand, IDs are fixed for a given build, a name used twice fails at link time, and the **Decoder** recovers names from the MAP file it already reads. Every **Front End** macro requires the file to be registered, so per-module enabling (#21) can apply to all of a Module's **Trace Events**.

## Considered Options

- **Hand-assigned `TRACE_MODULE` defines** (the original approach): the user had to keep track of which numbers were already taken.
- **Runtime counter** (ID claimed on first use): adds a check to the fast path, IDs can differ between boots, and the Decoder would need a registration event in the **Trace Log** to map numbers to names.
- **Descriptor address as the ID**: doesn't fit in the 12 module bits of the **Encoding**, so every Line event would grow to two **Trace Entries**.
- **`__FILE__`**: not a C identifier, so it can't name a link-time symbol; the Decoder would need the ELF file to read the strings back.
- **Shared Modules across files** (like Zephyr's `LOG_MODULE_DECLARE()`): rejected, because a Line event is (Module, line) and line numbers would become ambiguous.

## Consequences

- Only GCC/GNU ld is supported for now. It provides `__start_<section>`/`__stop_<section>` with no linker-script edits; IAR and Keil would need their own section handling.
- Registering more Modules than the 12-bit field can hold (4096) must be detected rather than wrapping silently.
