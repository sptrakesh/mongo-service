//
// Created by Rakesh on 30/12/2026.
//

#pragma once

#include <compare>
#include <string>

namespace spt::util::json
{
  /**
   * @class UnsafeString
   * @brief Represents a string value whose contents have not been automatically validated or protected.
   *
   * Objects of this type are typically used as fields in a visitable struct, where the default validation
   * of the string value is not desired (special data which are represented as strings, but cannot be
   * validated using ratio of standard characters to special characters, or similar type of simple string
   * validation logic).
   */
  struct UnsafeString final
  {
    UnsafeString() = default;
    ~UnsafeString() = default;

    UnsafeString( UnsafeString&& ) = default;
    UnsafeString& operator=( UnsafeString&& ) = default;

    UnsafeString( const UnsafeString& ) = delete;
    UnsafeString& operator=( const UnsafeString& ) = delete;

    explicit UnsafeString( std::string_view str ) : data{ str } {}
    explicit UnsafeString( const std::string& str ) : data{ str } {}
    explicit UnsafeString( std::string&& str ) : data{ std::move( str ) } {}

    explicit operator std::string() const { return data; }
    [[nodiscard]] const std::string& value() const { return data; }

    UnsafeString& operator=( std::string_view str )
    {
      data = str;
      return *this;
    }

    UnsafeString& operator=( const std::string& str )
    {
      data = str;
      return *this;
    }

    UnsafeString& operator=( std::string&& str )
    {
      data = std::move( str );
      return *this;
    }

    [[nodiscard]] constexpr bool operator==( const UnsafeString& rhs ) const = default;
    [[nodiscard]] constexpr bool operator==( const std::string& rhs ) const { return data == rhs; }
    [[nodiscard]] constexpr bool operator==( std::string_view rhs ) const { return rhs == data; }

    constexpr auto operator<=>(const UnsafeString&) const = default;

    [[nodiscard]] constexpr auto begin() { return data.begin(); }
    [[nodiscard]] constexpr auto end() { return data.end(); }
    [[nodiscard]] constexpr auto cbegin() const { return data.cbegin(); }
    [[nodiscard]] constexpr auto cend() const  { return data.cend(); }

    [[nodiscard]] constexpr auto at( std::size_t pos ) const { return data.at( pos ); }
    [[nodiscard]] constexpr auto operator[]( std::size_t pos ) const { return data[pos]; }

    [[nodiscard]] constexpr auto front() const { return data.front(); }
    [[nodiscard]] constexpr auto back() const { return data.back(); }

    [[nodiscard]] constexpr bool empty() const { return data.empty(); }
    [[nodiscard]] constexpr std::size_t size() const { return data.size(); }

    void reserve( std::size_t size ) { data.reserve( size ); }
    constexpr void clear() { data.clear(); }

  private:
    std::string data;
  };
}