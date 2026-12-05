#ifndef COMMON_INPUT_H_
#define COMMON_INPUT_H_

#include <cstdint>
#include <string_view>
#include <vector>

namespace aoc {

// Every line of `text`, without the '\n'. Empty lines in between are kept; a
// final newline does not produce an extra empty line. The views point into
// `text`, so they must not outlive it.
std::vector<std::string_view> SplitLines(std::string_view text);

// The parts of `text` between occurrences of `delimiter`. Empty parts are kept.
// The views point into `text`, so they must not outlive it.
std::vector<std::string_view> Split(std::string_view text, char delimiter);

// The integer that `text` consists of, e.g. "42" or "-7". The whole text must
// be the number: no spaces, no '+', nothing after the digits. Throws
// std::invalid_argument if it is not a number and std::out_of_range if it
// does not fit into int64_t, so a parsing mistake cannot pass silently.
std::int64_t ParseInt(std::string_view text);

// Every integer in `text`, in order. A '-' directly before a digit is a sign,
// unless it follows a digit itself: "x=-3" gives -3, but "3-5" gives 3 and 5.
std::vector<std::int64_t> ParseInts(std::string_view text);

}  // namespace aoc

#endif  // COMMON_INPUT_H_
