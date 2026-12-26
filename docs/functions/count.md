# Ukkonen::count

```cpp
int count(const std::string &pattern, const std::string &text,
          unsigned int k);
```

Counts the non-empty substrings of `text` whose edit distance from `pattern` is at most `k`.

## Parameters

| Name | Type | Description |
|---|---|---|
| `pattern` | `const std::string &` | The pattern to match. |
| `text` | `const std::string &` | The text in which matching substrings are counted. |
| `k` | `unsigned int` | The maximum edit distance allowed for a match. |

## Return value

Returns the number of non-empty substrings of `text` whose edit distance from `pattern` is at most `k`.

- Returns `0` if `pattern` is empty.
- Returns `0` if `text` is empty.
- Returns `0` if no substring satisfies the threshold.
- Counts different matching substrings separately, including those with the same starting position.

## Complexity

Let `m` be the length of `pattern`, `n` the length of `text`, and `k` the maximum allowed edit distance.

- **Time:** O(n · m · k).
- **Auxiliary working space:** O(k), excluding the O(r) storage used by the temporary vector of matching positions, where r is the number of matches.

The function calls `locate()` and returns the size of its result. It therefore has the same time complexity as `locate()`.

The implementation temporarily constructs the complete vector of matching positions. If there are `r` matches, this vector requires O(r) additional storage.

## Notes

- `count()` uses the same matching criteria as `locate()`.
- Every qualifying non-empty substring is counted separately.
- Use `locate()` when the starting and ending indices of the matches are also needed.

## Example

```cpp
#include "ukkonen.hpp"
#include <iostream>

int main() {
    Ukkonen uk;

    std::cout << uk.count("abc", "abxc", 1u) << '\n';
    std::cout << uk.count("abc", "xyz", 1u) << '\n';
    std::cout << uk.count("", "abc", 1u) << '\n';
}
```

Output:

```text
3
0
0
```
