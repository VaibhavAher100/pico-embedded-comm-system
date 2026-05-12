# ADR-005: No dynamic memory allocation

Date: 2026-05-12
Status: Accepted

## Context
The RP2040 has 264KB SRAM, no MMU, and no heap compaction. Long-running firmware
that allocates and frees fragments memory. ISRs run where malloc is unsafe.

## Decision
Static allocation only - no malloc/calloc/free anywhere. The text input buffer is
a fixed 17 bytes (16 chars + null), matching the radio packet format used later
in milestone 10.
