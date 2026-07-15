
---

### `NOTES.md`

```md
# Notes

Implementation summary:

- UDP transport implemented in C.
- Sender forwards packets immediately.
- Sender selectively duplicates packets to improve reliability while remaining under the 2x bandwidth constraint.
- Receiver forwards packets immediately to minimize latency.
- Solution optimized using repeated testing against the provided harness.

Final metrics:

- Deadline misses: 1.00%
- Bandwidth overhead: 1.98x
- Playout delay: 40 ms