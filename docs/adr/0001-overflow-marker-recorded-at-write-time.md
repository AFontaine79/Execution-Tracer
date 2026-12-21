# Overflow Marker is recorded at write time, not synthesized at Dump time

When **Overwrite Mode** is disabled and a **Trace Event** would take the last free slot of the **Trace Buffer**, the **Front End** records an **Overflow Marker** in that slot instead. Multi-entry events are put as a unit, checked for room for the whole event plus the marker. With **Overwrite Mode** enabled nothing is marked: discarding the oldest entries is the intended behavior, not an **Overflow**. We chose correctness over the cheaper alternative because the marker then always means real loss and sits exactly where the loss began.

## Considered Options

- **Dump-time detection** (the approach taken when closing #20): **Dump** emits a marker if the buffer is full when it starts. It keeps the **Front End** minimal, but the marker could be a false alarm (buffer exactly full with nothing lost), says nothing about *where* events were lost, and puts an entry in the **Trace Log** that never existed in the **Trace Buffer**.
- **Marking in Overwrite Mode too** (also proposed in #20): rejected, because overwriting is by design in that mode and a marker would describe expected behavior as a fault.

## Consequences

- Every Front End write costs one extra comparison, and two-entry events need a single combined put so the marker can never split an address from its value.
