# Ukkonen's Algorithm

> Banded dynamic programming for checking whether strings match within a maximum edit distance.

## Overview

Ukkonen's algorithm is used for approximate string matching. In Poozle, it provides two operations: checking whether two complete strings are within an edit-distance threshold, and finding all non-empty substrings of a text that match a given pattern within that threshold.

The implementation uses banded dynamic programming to avoid computing parts of the edit-distance table that cannot produce a match within the allowed threshold.

**Source file:** `libpz/fuzzy/ukkonen.cpp`

## When to use it

- Use `edit_within_k()` to compare two complete strings when only the threshold result is needed.
- Use `locate()` to find all matching substrings in a text.
- Use `count()` when only the number of matching substrings is required.
- Unlike Bitap, which is limited to patterns of at most 64 characters, Ukkonen's implementation does not have that pattern-length restriction.

If you need the exact edit distance between two complete strings, use the Levenshtein DP implementation instead.

## How it works

The implementation uses dynamic programming to calculate edit distances, but only computes the cells within a diagonal band of the table.

If the maximum allowed edit distance is `k`, a matching substring cannot have a length difference greater than `k` from the pattern. The same restriction applies to the DP table: cells outside `|i - j| <= k` cannot contribute to a result within the threshold.

Consequently, at most `2k + 1` cells are considered per row. Values greater than `k` are treated as irrelevant, using `INF = k + 1`.

Two rolling arrays, `prev` and `curr`, hold consecutive DP rows instead of storing the entire table.

### Example: `locate("abc", "abxc", 1)`

The pattern is `abc`, the text is `abxc`, and the maximum allowed edit distance is `1`.

The matching substrings are:

| Substring | Edit required | Edit distance |
|---|---|---:|
| `ab` | Delete `c` | 1 |
| `abx` | Substitute `c` with `x` | 1 |
| `abxc` | Insert `x` | 1 |

Therefore, `locate()` returns:

```cpp
std::vector<std::pair<int, int>>{
    {0, 1}, {0, 2}, {0, 3}
}
```

The indices are zero-based and inclusive. Each matching substring is returned separately, including substrings that share the same starting position.

## API

| Function | Purpose |
|---|---|
| `edit_within_k(s, t, k)` | Checks whether the edit distance between `s` and `t` is at most `k`. |
| `locate(pattern, text, k)` | Returns all matching non-empty substrings as `(start, end)` pairs. |
| `count(pattern, text, k)` | Returns the number of matching non-empty substrings. |

See the function reference pages for complete signatures, parameters, and return values.

## Performance

Let `m` be the pattern or first string length, `n` the text or second string length, and `k` the maximum allowed edit distance.

| Function | Time | Auxiliary working space |
|---|---|---|
| `edit_within_k()` | O(m · k) | O(k) |
| `locate()` | O(n · m · k) | O(k), excluding returned matches |
| `count()` | O(n · m · k) | O(k), excluding the temporary vector of matches |

`edit_within_k()` processes the first string using the banded DP table. `locate()` performs this computation for each possible starting position in the text. Both use two rolling arrays of size `2k + 3`.

`count()` calls `locate()` and counts the elements in its returned vector. Its temporary result storage therefore depends on the number of matches.

## Limitations

- `edit_within_k()` returns only whether the edit distance is within the threshold; it does not return the exact distance.
- `locate()` returns matching positions, not the edit distance of each match.
- Empty patterns and empty texts produce no matches in `locate()`.
- Empty substrings are not considered matches.
- `count()` constructs the matching-position vector internally, even though it returns only the count.

## Usage

```cpp
#include "ukkonen.hpp"
#include <iostream>

int main() {
    Ukkonen uk;

    std::string pattern = "abc";
    std::string text = "abxc";
    unsigned int k = 1;

    bool within_limit = uk.edit_within_k(pattern, "abx", k);
    std::cout << "Within limit: " << within_limit << '\n';

    auto matches = uk.locate(pattern, text, k);

    for (const auto& match : matches) {
        std::cout << "(" << match.first << ", " << match.second << ")\n";
    }

    std::cout << "Count: " << uk.count(pattern, text, k) << '\n';
}
```

Output:

```text
Within limit: 1
(0, 1)
(0, 2)
(0, 3)
Count: 3
```

## See also

- [edit_within_k()](../functions/edit-within-k.md)
- [locate()](../functions/locate.md)
- [count()](../functions/count.md)
