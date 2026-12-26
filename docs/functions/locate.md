# Ukkonen::locate

```cpp
std::vector<std::pair<int, int>>
locate(const std::string &pattern, const std::string &text, unsigned int k);
```

Finds every non-empty substring of `text` whose edit distance from `pattern` is at most `k`.

## Parameters

| Name | Type | Description |
|---|---|---|
| `pattern` | `const std::string &` | The pattern to match. |
| `text` | `const std::string &` | The text to search. |
| `k` | `unsigned int` | The maximum edit distance allowed for a match. |

## Return value

Returns a `std::vector<std::pair<int, int>>`. Each pair represents a matching substring in `text`:

- `start` is the starting index.
- `end` is the ending index.

Both indices are zero-based and inclusive.

If either `pattern` or `text` is empty, the function returns an empty vector. It also returns an empty vector when no substring satisfies the threshold.

Every qualifying substring is returned separately, even when multiple matches have the same starting position. Empty substrings are not considered.

## Complexity

Let `m` be the length of `pattern`, `n` the length of `text`, and `k` the maximum allowed edit distance.

- **Time:** O(n · m · k).
- **Auxiliary working space:** O(k), excluding the returned vector.

For each possible starting position in `text`, the implementation processes the pattern using banded dynamic programming. At most `2k + 1` cells are considered per row.

The returned vector requires additional storage proportional to the number of matches.

## Notes

- The function returns positions, not the edit distances of the matching substrings.
- A matching substring can be shorter or longer than the pattern, provided the length difference is at most `k`.
- The implementation considers substring lengths from `max(1, m - k)` through `m + k`, subject to the remaining text length.
- Use `edit_within_k()` to compare two complete strings, or `count()` when only the number of matches is needed.

## Example

```cpp
#include "ukkonen.hpp"
#include <iostream>

int main() {
    Ukkonen uk;

    auto matches = uk.locate("abc", "abxc", 1u);

    for (const auto& match : matches) {
        std::cout << "(" << match.first << ", " << match.second << ")\n";
    }
}
```

Output:

```text
(0, 1)
(0, 2)
(0, 3)
```
