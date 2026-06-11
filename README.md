# Huffman Text Compressor

Lossless text compression in C++ using Huffman coding. Builds an optimal prefix-code tree from character frequencies, encodes input into a compact bitstring, and reconstructs the original with 100% accuracy.

## How it works

1. **Frequency map** — count occurrences of each character in the input
2. **Min-heap** — insert all characters as leaf nodes ordered by frequency
3. **Build tree** — repeatedly merge the two lowest-frequency nodes until one root remains
4. **Generate codes** — traverse the tree; left edge = `0`, right edge = `1`
5. **Encode** — replace each character with its Huffman code
6. **Decode** — walk the tree bit-by-bit to reconstruct the original string

## Build & run

```bash
g++ -O2 -std=c++17 -o huffman huffman.cpp
./huffman
```

Requires GCC 7+ or any C++17-compliant compiler. No external dependencies.

## Results (10 samples)

| # | Input type     | Saved |
|---|----------------|-------|
| 1 | Pangram        | 44.19% |
| 2 | High repeat    | 71.88% |
| 3 | Lorem ipsum    | 49.58% |
| 4 | Single char    | 87.50% |
| 5 | Binary-like    | 87.50% |
| 6 | DNA sequence   | 75.00% |
| 7 | JSON           | 48.89% |
| 8 | English prose  | 51.81% |
| 9 | Low entropy    | 87.50% |
|10 | High entropy   | 42.15% |

**Average compression: 64.60% — all decoded with 100% accuracy.**

Compression gain scales inversely with alphabet size. Single-symbol and binary inputs hit ~87.5%; natural English (27–30 unique chars) settles around 42–52%.

## Complexity

| Step         | Time       | Space  |
|--------------|------------|--------|
| Frequency map | O(n)      | O(k)   |
| Build tree   | O(k log k) | O(k)   |
| Encode       | O(n)       | O(n)   |
| Decode       | O(m)       | O(k)   |

`n` = input length, `k` = unique characters, `m` = encoded bits.

## Limitations

- The Huffman tree (codebook) must be transmitted alongside the encoded data for decoding — this overhead is not counted in the compression ratio above.
- Best suited for texts with skewed character distributions. Near-uniform distributions (high entropy) yield modest gains (~40%).
- Operates on characters, not bytes or words; byte-level or context-aware variants can outperform this on binary data.
