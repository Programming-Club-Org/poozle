# `LayeredFuzzyMatcher::search`

```cpp
  std::vector<Match> search(const std::string &text, st32 max_errors) const;
```

Finds all substrings of `text` within `max_errors` edits of the matcher's pattern.

## Parameters

| Name | Type | Description |
|------|------|-------------|
| `pattern` | `const std::string &` | Passed to the constructor. At most 64 characters. |
| `text` | `const std::string &` | Text to search. |
| `max_errors` | `st32` (`int`) | Maximum edits, `0 <= max_errors < pattern length`. |

## Return value

- **Normal case:** a vector of `Match` (`start_index`, `end_index`, `distance`), ordered
  by `end_index`, then `start_index`. Indices are 0-based bytes and `end_index` is
  inclusive. Matches can overlap.
- **Empty result:** returned when nothing matches, the pattern or text is empty, or the
  text is shorter than `pattern length - max_errors`.
- **Special values:** none.

## Errors

Both errors are thrown as `std::runtime_error`. The message starts with `PzError`
and ends with the numeric error code.

| `PzError::PzErrorType` value | Code | When |
|-------|------|------|
| `PZ_LONG_PATTERN_ERROR` | 8 | The constructor gets a pattern longer than 64 characters. |
| `PZ_INVALID_ANALYSIS_TYPE` | 6 | `max_errors` is out of range and neither the pattern nor the text is empty. |

## Complexity

- **Time:** O(n · k + C · (m + k) · m), where `n` = text length, `m` = pattern length,
  `k` = `max_errors` and `C` = candidate end positions.
- **Space:** O((m + k) · m) working memory per candidate, plus candidates and results.

## Notes

- `max_errors` is not checked if the pattern or text is empty.
- For patterns longer than 64 characters, use Ukkonen instead.

## Example

```cpp
#include <iostream>
#include "include/Bitap.hpp"

int main() {
  const std::string text = "say helo world";
  LayeredFuzzyMatcher matcher("hello");
  for (const auto &m : matcher.search(text, 1)) {
    std::cout << m.start_index << ' ' << m.end_index << ' ' << m.distance << ' '
              << text.substr(m.start_index, m.end_index - m.start_index + 1) << '\n';
  }
}
```

Output (copied from a real run):

```
4 7 1 helo
```

## See also

- [Bitap algorithm](../algorithms/bitap.md)
