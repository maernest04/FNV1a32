# FNV-1a 32-bit Hash Tools

This directory contains two C programs for working with FNV-1a 32-bit hashes, typically used for fast, non-cryptographic hashing (e.g., matching string names to 32-bit IDs for CAN bus communication).

## Files

1.  **`fnv1a32_hash.c`**: Calculates and prints the FNV-1a 32-bit hash (in both Hexadecimal and Decimal) for a predefined list of strings.
2.  **`fnv1a32_decode.c`**: Simulates "decoding" an FNV-1a hash. Since hashes cannot be mathematically reversed, this uses a dictionary lookup approach to match a known hash back to its original string.

## Prerequisites

To run these scripts, you need a C compiler (`gcc` or `clang`). On macOS, this is provided by Xcode Command Line Tools.

## How to Compile and Run

Open your terminal, navigate to this directory, and run the following commands:

### 1. Running the Hash Generator (`fnv1a32_hash.c`)

**Compile:**
```bash
gcc fnv1a32_hash.c -o fnv1a32_hash
```

**Run:**
```bash
./fnv1a32_hash
```

### 2. Running the Hash Decoder Simulator (`fnv1a32_decode.c`)

**Compile:**
```bash
gcc fnv1a32_decode.c -o fnv1a32_decode
```

**Run:**
```bash
./fnv1a32_decode
```

## Note on Hash Collisions
The FNV-1a algorithm is designed to minimize collisions, but because it reduces an arbitrary-length string down to a fixed 32-bit integer, collisions are mathematically possible. If two strings generate the exact same hash, the dictionary decoder will only ever return the first one it finds in the list.
# FNV1a32
