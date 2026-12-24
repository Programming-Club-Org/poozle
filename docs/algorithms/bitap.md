# Bitap (layered)

> Finds substrings of a text that match a short pattern with at most `k` edits.

## Overview

Bitap (layered) is one of the building blocks of Poozle's fuzzy module. A bit-parallel
filter finds where matches end, and a small dynamic-programming (DP) step then finds
where they start and their exact edit distance.

**Source file:** `libpz/fuzzy/Bitap.cpp`

## When to use it

- Use it when the pattern has at most 64 characters and matches are sparse.
- Avoid it when the pattern is longer than 64 characters. Use Ukkonen instead.

## How it works

1. **Filter.** Scans the text once, keeping one bit mask for each error level from 0
   to `k`. It records each position where a match with at most `k` edits ends.
2. **Verify.** For each recorded position, computes the edit distance of every
   substring ending there, up to `m + k` characters long, and returns those within `k`.

Worked example: pattern `cat`, text `cart`, `k = 1`.

```
start  end  substring  distance  edit needed to turn it into "cat"
0      1    ca         1         add t
0      2    car        1         change r to t
0      3    cart       1         remove r
```

## API

| Function | Answers |
|----------|---------|
| `LayeredFuzzyMatcher::search` | Where does the pattern occur within `k` edits, and at what distance? |

Full signature and parameters: see the function reference page.

## Performance

| Measure | Value |
|---------|-------|
| Time | O(n · k + C · (m + k) · m) |
| Space | O((m + k) · m) working memory per candidate, plus candidates and results |
| Measured | 13 to 17 µs Bitap search and 1.4 to 2.5 ms total, on a 101-byte, 2-line file |

`n` = text length, `m` = pattern length, `C` = candidate end positions.

**How to reproduce:** run the CLI example under Usage. Timings vary between runs and
machines. The first figure is from the result header line, the total from the last line.

## Limitations

- Patterns can be at most 64 characters.
- `k` must be smaller than the pattern length.
- Matching is case-sensitive and byte by byte.
- When many positions are candidates, the DP step dominates the running time.

## Usage

CLI example, run from the `poozle-cli` directory. `notes.txt` contains these two lines:

```
I recieved gulab jamun, and kaju katli. They cooked rice. we receive what we do.
we recieve nothing.
```

```bash
./poozle -f -k 2 -e receive ../../../notes.txt
```

Output:

```
◆ POOZLE  Fuzzy·Bitap · "receive"  edits<=2

▸ notes.txt  3 hits  101 B · 2 lines · Bitap filter + DP verifier · 15 us
  1:3   ~2   I recieved gulab jamun, and kaju katli. They cooked rice. we receive what we do.
  1:62  ~0   I recieved gulab jamun, and kaju katli. They cooked rice. we receive what we do.
  2:4   ~2   we recieve nothing.

── 3 hits in 1 source · 2.5 ms
```

Each hit shows `line:column` and `~distance`. The library returns every overlapping
match, so it gives more results than the 3 hits shown here.

Library example:

```cpp
#include <iostream>
#include "include/Bitap.hpp"

int main() {
  LayeredFuzzyMatcher matcher("cat");
  for (const auto &m : matcher.search("cart", 1)) {
    std::cout << m.start_index << ' ' << m.end_index << ' ' << m.distance << '\n';
  }
}
```

## See also

- [Function reference](../functions/search.md)
