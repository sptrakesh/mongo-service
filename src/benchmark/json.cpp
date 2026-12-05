#include "model.hpp"

#include <print>

using namespace spt::util;

namespace
{
  namespace ptest
  {
    test::serial::Full create()
    {
      auto obj = test::serial::Full{};
      obj.notVisitable.identifier = "xyz-987";
      obj.notVisitable.integer = 456;
      obj.customFields.id = "lmn-456";
      obj.identifier = "abc-123"s;
      obj.nested = test::serial::Full::Nested{ .identifier = "nested-123"s, .integer = 1234, .number = 1.234, .date = std::chrono::system_clock::now(), .numbers = { 1.2, 2.3, 3.4 } };
      obj.nesteds = {
        test::serial::Full::Nested{ .identifier = "nested-1"s, .integer = 1, .number = 1.1, .date = std::chrono::system_clock::now(), .numbers = { 1.1, 1.2, 1.3 } },
        test::serial::Full::Nested{ .identifier = "nested-2"s, .integer = 2, .number = 2.1, .date = std::chrono::system_clock::now(), .numbers = { 2.1, 2.2, 2.3 } },
        test::serial::Full::Nested{ .identifier = "nested-3"s, .integer = 3, .number = 3.1, .date = std::chrono::system_clock::now(), .numbers = { 3.1, 3.2, 3.3 } }
      };
      obj.nestedp = std::make_shared<test::serial::Full::Nested>();
      obj.nestedp->identifier = "nested-p"s;
      obj.nestedp->integer = 234;
      obj.nestedp->number = 234.567;
      obj.nestedp->date = std::chrono::system_clock::now();
      obj.nestedp->numbers = { 1.2, 2.3, 3.4 };
      obj.strings = { "one"s, "two"s, "three"s };
      obj.ostring = "some string value"s;
      obj.obool = true;
      obj.time = std::chrono::system_clock::now();
      obj.boolean = true;
      return obj;
    }

    constexpr auto iterations = 10'000;

    std::chrono::nanoseconds json()
    {
      const auto start = std::chrono::high_resolution_clock::now();

      auto obj = create();
      for ( auto i = 0; i < iterations; ++i )
      {
        [[maybe_unused]] auto str = json::str( obj );
      }

      const auto end = std::chrono::high_resolution_clock::now();
      return std::chrono::duration_cast<std::chrono::nanoseconds>( end - start );
    }

    std::chrono::nanoseconds json2()
    {
      const auto start = std::chrono::high_resolution_clock::now();

      auto obj = create();
      for ( auto i = 0; i < iterations; ++i )
      {
        [[maybe_unused]] auto str = json2::marshall( obj );
      }

      const auto end = std::chrono::high_resolution_clock::now();
      return std::chrono::duration_cast<std::chrono::nanoseconds>( end - start );
    }
  }
}

auto main() -> int
{
  double low = 100.0;
  double high = 0.0;

  for ( auto i = 0; i < 10; ++i )
  {
    const auto json = ptest::json().count();
    const auto json2 = ptest::json2().count();
    const auto divisor = ( json + json2 ) / 2.0;
    const auto pct = ( 1.0 * std::abs( json2 - json ) / divisor ) * 100.0;

    if ( json2 > json )
    {
      std::println( "{} Boost::json is faster than simdjson by {} %", i, pct );
      low = std::min( low, pct );
      high = std::max( high, pct );
    }
    else
    {
      std::println( "{} simdjson is faster than Boost::json by {} %", i, pct );
      low = std::min( low, pct );
      high = std::max( high, pct );
    }
  }

  std::println( "Range of performance improvement: {} - {} %", low, high );
}
