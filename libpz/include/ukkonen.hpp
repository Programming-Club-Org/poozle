#ifndef UKKONEN_HPP
#define UKKONEN_HPP

#include <pz_cxx_std.hpp>

class Ukkonen {
public:
  /**
   * @brief Checks whether two strings have an edit distance of at most k.
   *
   * Uses Ukkonen's banded dynamic programming algorithm to determine whether
   * the edit distance between s and t is within the specified threshold.
   *
   * @param s The first string.
   * @param t The second string.
   * @param k The maximum edit distance allowed.
   * @return true if the edit distance is at most k, false otherwise.
   *
   * @note Time complexity: O(m * k), where m is the length of s.
   *       Space complexity: O(k).
   *       Use locate() when searching for matching substrings in a text.
   */
  bool edit_within_k(const std::string &s, const std::string &t,
                     unsigned int k);

  /**
   * @brief Finds all non-empty substrings of text within edit distance k
   *        of pattern.
   *
   * Each match is represented by a pair (start, end), where both indices
   * are zero-based and inclusive. Different matching substrings are returned
   * separately, even when they have the same starting position.
   *
   * @param pattern The pattern string to match.
   * @param text The text to search within.
   * @param k The maximum edit distance allowed for a match.
   * @return A vector of (start, end) pairs representing matching substrings.
   *
   * @note Time complexity: O(n * m * k), where m is the pattern length
   *       and n is the text length.
   *       Auxiliary working space: O(k), excluding the returned vector.
   *       Use count() when only the number of matches is needed.
   */
  std::vector<std::pair<int, int>>
  locate(const std::string &pattern, const std::string &text, unsigned int k);

  /**
   * @brief Counts all non-empty substrings of text within edit distance k
   *        of pattern.
   *
   * @param pattern The pattern string to match.
   * @param text The text to search within.
   * @param k The maximum edit distance allowed for a match.
   * @return The number of matching non-empty substrings.
   *
   * @note Time complexity: O(n * m * k), where m is the pattern length
   *       and n is the text length.
   *       Auxiliary working space: O(k), excluding the temporary vector
   *       of matching positions constructed by locate().
   *       Use locate() when the matching positions are also required.
   */
  int count(const std::string &pattern, const std::string &text,
            unsigned int k);
};

#endif // UKKONEN_HPP