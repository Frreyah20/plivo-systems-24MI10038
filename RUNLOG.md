# Run Log

Final successful run:

Profile: A.json

Playout Delay: 40 ms

Results:

- Frames: 1500
- Deadline Misses: 15 (1.00%)
- Bandwidth Overhead: 1.98x
- Result: VALID

Command used:

```bash
make clean && make
python3 run.py --profile profiles/A.json --delay_ms 40