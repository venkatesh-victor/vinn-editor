#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "piece_table.h"

Piece::Piece(Source source, std::size_t start, std::size_t length, std::string_view buffer)
  : source { source },
    start  { start },
    length { length }
{
  for (std::size_t i { 0 }; i < this->length; i++)
  {
    if (buffer[this->start + i] == '\n')
      this->newline_offsets.push_back(i);
  }
}

PieceTable::PieceTable(const char* file_name)
{
  std::ifstream file { file_name };

  if (!file.is_open())
    std::cerr << "Unable to open the file" << '\n';

  std::ostringstream file_string;
  file_string << file.rdbuf();
  this->original = file_string.str();
  this->add = "";

  if (this->original.empty())
    this->original = "";

  Piece initial_piece { Source::Original, 0, this->original.length(), this->original };
  this->pieces.push_back(initial_piece);
  this->recomputeStats();
}

void PieceTable::insertChar(const std::size_t line_index, const std::size_t column_index, const char ch)
{
  this->insertChar(this->getPosFromLineColumn(line_index, column_index), ch);
}

void PieceTable::deleteChar(const std::size_t line_index, const std::size_t column_index)
{
  this->deleteChar(this->getPosFromLineColumn(line_index, column_index));
}

// NOTE: Need to optimize this. Every time a char is inserted it goes through every pieces of the table.
void PieceTable::insertChar(const std::size_t pos, const char character)
{
  this->stats_clean = false;
  std::size_t add_start { this->add.size() };
  this->add.push_back(character);
  Piece new_piece { Source::Add, add_start, 1, this->add };

  std::size_t current_pos { 0 };
  for (std::size_t i{}; i < this->pieces.size(); i++)
  {
    Piece& piece = this->pieces[i];
    std::string_view buffer = (piece.source == Source::Add) ? this->add : this->original;
    std::size_t offset_in_piece { pos - current_pos };

    if (current_pos + piece.length >= pos)
    {
      // Cursor is at the start of a piece.
      if (offset_in_piece == 0)
      {
        Piece* prev_piece { &this->pieces[i - 1] };
        
        if (prev_piece &&
            prev_piece->source == Source::Add &&
            prev_piece->start + prev_piece->length == add_start)
        {
          prev_piece->length += 1;
          if (character == '\n')
            prev_piece->newline_offsets.push_back(prev_piece->length - 1);
        }
        else 
        {
          this->pieces.insert(this->pieces.begin() + i, new_piece);
        }
      }

      // Cursor is at the end of a piece.
      else if (offset_in_piece == piece.length)
      {
        if (piece.source == Source::Add &&
            piece.start + piece.length == add_start)
        {
          piece.length += 1;
          if (character == '\n')
            piece.newline_offsets.push_back(piece.length - 1);
        }
        else 
        {
          this->pieces.insert(this->pieces.begin() + i + 1, new_piece);
        }
      }

      // Cursor is at the middle of a piece
      else 
      {
        Piece left  { piece.source, piece.start, offset_in_piece, buffer };
        Piece right { piece.source, piece.start + offset_in_piece, piece.length - offset_in_piece, buffer};

        this->pieces[i] = left;
        this->pieces.insert(this->pieces.begin() + i + 1, { new_piece, right });
      }

      return;
    }

    current_pos += piece.length;
  }
}

// NOTE: Need to optimize this. every time  a char is deleted, it goes through every pieces of the table.
void PieceTable::deleteChar(const std::size_t pos)
{
  this->stats_clean = false;
  std::size_t current_pos { 0 };

  for (std::size_t i { 0 }; i < this->pieces.size(); i++)
  {
    Piece& piece = this->pieces[i];
    std::string_view buffer = (piece.source == Source::Add) ? this->add : this->original;

    if (current_pos + piece.length > pos)
    {
      std::size_t offset_in_piece { pos - current_pos };

      // The piece has only one char.
      if (this->pieces[i].length == 1)
      {
        if (this->pieces.size() > 1)
        {
          this->pieces.erase(this->pieces.begin() + i);
        }

        else 
        {
          this->pieces[i].length = 0;
          this->pieces[i].newline_offsets.clear();
        }
        return;
      }

      // Cursor at the start of a piece.
      if (offset_in_piece == 0)
      {
        if (!piece.newline_offsets.empty() && piece.newline_offsets.front() == 0)
          piece.newline_offsets.erase(piece.newline_offsets.begin());

        for (std::size_t& nl_offset: piece.newline_offsets)
          nl_offset -= 1;

        piece.start  += 1;
        piece.length -= 1;
      }
      
      // Cursor at the end of a piece.
      else if (offset_in_piece == piece.length - 1)
      {
        if (!piece.newline_offsets.empty() && piece.newline_offsets.back() == piece.length - 1)
          piece.newline_offsets.pop_back();

        piece.length -= 1;
      }

      // Cursor at the middle of a piece.
      else
      {
        Piece left  { piece.source, piece.start, offset_in_piece, buffer };
        Piece right { piece.source, piece.start + offset_in_piece + 1, piece.length - offset_in_piece - 1, buffer };
        this->pieces[i] = left;
        this->pieces.insert(this->pieces.begin() + i + 1, right);
      }

      return;
    }
    
    current_pos += piece.length;
  }
}

void PieceTable::recomputeStats() const
{
  if (stats_clean)
    return;

  this->cached_line_count = this->countLines();      
  this->cached_longest_line_len = this->findLongestLineLen();
  this->stats_clean = true;
}

std::size_t PieceTable::countLines() const
{
  std::size_t line_count { 1 };
  
  for (const auto& piece : this->pieces)
    line_count += getNumberOfLinesInPiece(piece);

  return line_count;
}

std::size_t PieceTable::findLongestLineLen() const 
{
  std::size_t longest_len { 0 };
  std::size_t current_len { 0 };

  for (const auto& piece : this->pieces)
  {
    const std::string& buffer {
      (piece.source == Source::Add) ? this->add : this->original
    };

    for (std::size_t i { 0 }; i < piece.length; i++)
    {
      char ch = buffer[piece.start + i];

      if (ch == '\n')
      {
        longest_len = std::max(longest_len, current_len);
        current_len = 0;
      }

      else if (ch != '\r')
      {
        current_len += 1;
      }
    }
  }

  return std::max(longest_len, current_len);
}


std::size_t PieceTable::getLineCount() const
{
  this->recomputeStats();
  return this->cached_line_count;
}

std::size_t PieceTable::getNumberOfLinesInPiece(const Piece& piece) const
{
  std::size_t line_count { 0 };
  const std::string& buffer { (piece.source == Source::Add) ? this->add : this->original };

  for (std::size_t i { 0 }; i < piece.length; i++)
  {
    if (buffer[piece.start + i] == '\n')
      line_count += 1;
  }

  return line_count;
}

// NOTE: Is this inefficent? it is giving a new string object instead of a string reference.
std::string PieceTable::getLine(std::size_t target_line) const
{
  std::string result {};
  std::size_t current_line { 0 };

  for (const auto& piece : this->pieces)
  {
    const std::string& buffer { (piece.source == Source::Add) ? this->add : this->original };

    for (std::size_t i { 0 }; i < piece.length; i++)
    {
      char ch = buffer[piece.start + i];

      if (current_line < target_line)
      {
        if (ch == '\n')
          current_line += 1;
      }
      else
      {
        if (current_line == target_line)
        {
          if (ch == '\n')
            return result;

          if (ch != '\r')
            result.push_back(ch);
        }
      }
    }
  }

  return result;
}

std::size_t PieceTable::getMaxLineLength()
{
  this->recomputeStats();
  return this->cached_longest_line_len;
}

std::size_t PieceTable::getPosFromLineColumn(std::size_t target_line, std::size_t target_col) const
{
  std::size_t current_pos  { 0 };
  std::size_t current_line { 0 };

  for (const auto& piece : this->pieces)
  {
    if (current_line + piece.newline_offsets.size() >= target_line)
    {
      std::size_t needed_newlines { target_line - current_line };
      std::size_t line_start_in_piece { 0 };
      std::size_t line_end_in_piece   { 0 };

      if (needed_newlines > 0)
      {
        line_start_in_piece = piece.newline_offsets[needed_newlines - 1] + 1;
        current_line = target_line;
      }

      if (needed_newlines < piece.newline_offsets.size())
        line_end_in_piece = piece.newline_offsets[needed_newlines];
      else
        line_end_in_piece = piece.length;

      std::size_t available_char { line_end_in_piece - line_start_in_piece };

      if (target_col <= available_char)
        return current_pos + line_start_in_piece + target_col;
      if (needed_newlines < piece.newline_offsets.size())
        return current_pos + line_end_in_piece;
        
      target_col -= available_char;
    }

    else 
    {
      current_line += piece.newline_offsets.size();
    }
    current_pos  += piece.length;
  }

  return current_pos;
}

// NOTE: Opening a file with "\r\n", the '\r' needs to be trimmed.
std::vector<std::string> PieceTable::getLines(std::size_t start_line, std::size_t end_line) const
{
  if (start_line >= end_line)
    return {};

  std::vector<std::string> lines;
  std::size_t current_line { 0 };
  std::string current_text;


  for (const auto& piece: this->pieces)
  {
    const std::string& buffer = (piece.source == Source::Add) ? this->add : this->original;
    if (current_line + piece.newline_offsets.size() >= start_line)
    {
      std::size_t slice_start { 0 };
      for (const std::size_t& nl_offset : piece.newline_offsets)
      {
        if (current_line >= start_line)
        {
          current_text.append(buffer, piece.start + slice_start, nl_offset - slice_start);
          lines.push_back(std::move(current_text));
          current_text.clear();

          if (current_line + 1 == end_line)
            return lines;
        }

        slice_start = nl_offset + 1;
        current_line += 1;
      }
      
      // Push the remaining characters if remain after last nl_offset.
      if (current_line >= start_line && slice_start < piece.length)
        current_text.append(buffer, piece.start + slice_start, piece.length - slice_start);
    }

    else 
    {
      current_line += piece.newline_offsets.size();
    }
  }

  // Push the remaining characters (The final line of the file with no '\n')
  if (current_line >= start_line && current_line < end_line)
    lines.push_back(current_text);

  return lines;
}

