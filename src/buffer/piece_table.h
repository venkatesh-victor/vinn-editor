#ifndef __PIECE_TABLE_H
#define __PIECE_TABLE_H

#include <string>
#include <vector>
#include <stddef.h>
#include <cstddef>
#include <cstdint>

// Original : "Hello World"
// Add      : "Big !"

// • [0] { buffer: Original, start: 0, length: 6 } → "Hello "
// • [1] { buffer: Add,      start: 0, length: 4 } → "Big "
// • [2] { buffer: Original, start: 6, length: 5 } → "World"
// • [3] { buffer: Add,      start: 4, length: 1 } → "!"

enum class Source : std::uint8_t
{
  Original,
  Add,
};

class Piece
{
public:
  Source source;
  std::size_t start;
  std::size_t length;
  std::vector<std::size_t> newline_offsets;

  Piece(Source source, std::size_t start, std::size_t length, std::string_view buffer);
};

class PieceTable
{
private:
  std::string original;
  std::string add;
  std::vector<Piece> pieces;

  mutable bool stats_clean { false };
  mutable std::size_t cached_line_count { 1 };
  mutable std::size_t cached_longest_line_len { 0 };

  std::size_t getNumberOfLinesInPiece(const Piece& piece) const;
  std::size_t findLongestLineLen() const;
  std::size_t countLines() const;

  void recomputeStats() const;

public:
  PieceTable(const char* file_name);
  void insertChar(const std::size_t line_index, const std::size_t column_index, const char ch);
  void deleteChar(const std::size_t line_index, const std::size_t column_index);
  void insertChar(const std::size_t pos, const char character);
  void deleteChar(const std::size_t pos);
  
  std::size_t getPosFromLineColumn(std::size_t target_line, std::size_t target_col) const;
  std::size_t getLineCount() const;
  std::string getLine(const std::size_t target_line) const;
  std::size_t getMaxLineLength();

  std::vector<std::string> getLines(std::size_t start_line, std::size_t end_line) const;
};

#endif

