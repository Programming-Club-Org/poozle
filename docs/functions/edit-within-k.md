# Ukkonen::edit_within_k

```cpp
bool edit_within_k(const std::string &s, const std::string &t,
                   unsigned int k);
```

Checks whether the edit distance between two strings is at most `k`.

## Parameters

| Name | Type | Description |
|---|---|---|
| `s` | `const std::string &` | The first string. |
| `t` | `const std::string &` | The second string. |
| `k` | `unsigned int` | The maximum edit distance allowed. |

## Return value

Returns `true` if the edit distance between `s` and `t` is at most `k`, and `false` otherwise.

- Two empty strings have edit distance `0`.
- The edit distance between an empty string and a non-empty string is the length of the non-empty string.
- If the absolute difference between the string lengths exceeds `k`, the function returns `false` immediately.

## Complexity

Let `m` be the length of `s`.

- **Time:** O(m · k).
- **Space:** O(k), using two rolling arrays of size `2k + 3`.

## Notes

- The function returns a threshold result, not the exact edit distance.
- It uses the difference in string lengths as an early rejection condition.
- Use `locate()` when searching for matching substrings within a larger text.

## Example

```cpp
#include "ukkonen.hpp"
#include <iostream>

int main() {
    Ukkonen uk;

    std::cout << std::boolalpha;
    std::cout << uk.edit_within_k("abc", "abx", 1u) << '\n';
    std::cout << uk.edit_within_k("abc", "xyz", 1u) << '\n';
    std::cout << uk.edit_within_k("", "ab", 2u) << '\n';
}
```

Output:

```text
true
false
true
```
