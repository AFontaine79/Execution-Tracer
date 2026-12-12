# Execution Tracer

A low-overhead tool for recording the sequencing of firmware on an MCU and translating that record into human-readable form off-target.

## Language

### On-target

**Trace Point**:
One placement of a **Front End** macro in user code.
_Avoid_: Trace call, log statement

**Trace Event**:
The record produced when a **Trace Point** executes, made of one or more **Trace Entries**.
_Avoid_: Trace (as a noun), log message

**Trace Entry**:
One 32-bit word in the **Trace Buffer** or an **Encoded Trace Log**.
_Avoid_: Trace value, trace word, slot

**Trace Buffer**:
The on-target circular RAM buffer that holds **Trace Entries** until a **Dump**.
_Avoid_: Trace log (for the on-target buffer), queue

**Dump**:
The act of draining all pending **Trace Entries** from the **Trace Buffer** and handing them to the **Back End** to write.
_Avoid_: Offload, forward, transmit, flush

**Front End**:
The set of macros through which application code records **Trace Events** into the **Trace Buffer**.
_Avoid_: Trace interface

**Back End**:
A user-provided destination that writes out the **Trace Entries** handed to it by a **Dump**, such as a UART, RTT channel or flash snapshot.
_Avoid_: Physical interface (as a synonym), transport

**Module**:
A single source file registered with the tracer under a unique name, so the **Decoder** can attribute **Trace Events** to it.
_Avoid_: Component, file ID, module number

**Memory-Mapped Register**:
A hardware register accessed through the MCU's address space, whether it belongs to a vendor peripheral or to a CPU-core block; CPU core registers such as R0–R15 are not included.
_Avoid_: SFR, special function register, peripheral register

**Overwrite Mode**:
A setting that, when enabled, makes recording into a full **Trace Buffer** discard its oldest **Trace Entries**; when disabled, new **Trace Events** are discarded instead.
_Avoid_: Drop mode, non-overwrite mode

**Overflow**:
The loss of a **Trace Event** because the **Trace Buffer** was full; it occurs only when **Overwrite Mode** is disabled.
_Avoid_: Clobber, buffer full (as a synonym)

**Overflow Marker**:
The **Trace Event** occupying the last free slot of the **Trace Buffer**, recorded in place of the event whose arrival began an **Overflow**.

### Usage patterns

**Post-Mortem Tracing**:
Using the tracer to record continuously and **Dump** only after a reset or fault, to see what led up to it.
_Avoid_: Crashlytics mode

**Continuous Tracing**:
Using the tracer to **Dump** repeatedly while the firmware runs, producing a live **Trace Log**.
_Avoid_: Streaming mode, live mode

### Off-target

**Trace Log**:
The record of a run's **Trace Events** off-target, in either its **Encoded Trace Log** or **Decoded Trace Log** form; whether it is streamed live or saved to a file doesn't matter. Bare "trace log" is fine in conversation, but documentation names the form.
_Avoid_: Trace dump, trace buffer (for the off-target stream)

**Encoded Trace Log**:
The **Trace Log** as the **Trace Entries** produced by **Dumps**, in some **Log Format**, readable only through the **Decoder**.
_Avoid_: Binary trace log, hex trace log, raw log

**Decoded Trace Log**:
The human-readable form of a **Trace Log**, produced by the **Decoder** from an **Encoded Trace Log**.
_Avoid_: Trace listing, trace report, trace output

**Encoding**:
The bit layout that defines how a **Trace Event** is represented as **Trace Entries**.
_Avoid_: Protocol, wire format

**Log Format**:
The representation in which **Trace Entries** are serialized into an **Encoded Trace Log**, such as ASCII hex text; every Log Format still carries the **Encoding** and requires the **Decoder**.
_Avoid_: Output format

**Reader**:
A source from which the **Decoder** pulls the **Trace Entries** of an **Encoded Trace Log**, such as a file or serial port.
_Avoid_: Trace source

**Decoder**:
The off-target tool that turns an **Encoded Trace Log** into a **Decoded Trace Log** using the firmware's MAP and SVD files.
_Avoid_: Parser, analyzer
