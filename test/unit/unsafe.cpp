//
// Created by Rakesh on 30/12/2026.
//

#include <sstream>
#include <thread>
#include <boost/uuid/uuid_generators.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "../../src/common/util/json/json.hpp"
#include "../../src/common/util/json/json2.hpp"
#include "../../src/common/util/serialise.hpp"
#include "../../src/common/visit_struct/visit_struct_intrusive.hpp"

using std::operator""s;
using std::operator""sv;

namespace
{
  namespace punsafe
  {
    struct User
    {
      BEGIN_VISITABLES(User);
      VISITABLE(spt::util::json::UnsafeString, data);
      VISITABLE(std::string, email);
      END_VISITABLES;
    };
  }
}

SCENARIO( "UnsafeString Serialisation test suite", "[unsafe]" )
{
  GIVEN( "JSON representation for User" )
  {
    const auto json = R"json({"data":"%%^^$$##@@","email":"test@example.com"})json"sv;

    WHEN( "Parsing from JSON" )
    {
      const auto u = spt::util::json::unmarshall<punsafe::User>( json );
      CHECK( u.data == "%%^^$$##@@"sv );
      CHECK( u.email == "test@example.com" );
    }

    AND_WHEN( "Serialising to JSON using boost" )
    {
      const auto u = spt::util::json::unmarshall<punsafe::User>( json );
      const auto json2 = spt::util::json::str( u );
      CHECK( json2 == json );
    }

    AND_WHEN( "Serialising to JSON using simdjson" )
    {
      const auto u = spt::util::json::unmarshall<punsafe::User>( json );
      const auto json2 = spt::util::json2::marshall( u );
      CHECK( json2 == json );
    }

    AND_WHEN( "Serialising to BSON" )
    {
      const auto u = spt::util::json::unmarshall<punsafe::User>( json );
      const auto u2 = spt::util::unmarshall<punsafe::User>( spt::util::marshall( u ) );
      CHECK( u2.data == u.data );
      CHECK( u2.data == "%%^^$$##@@"s );
      CHECK( u2.data == "%%^^$$##@@"sv );
      CHECK( u2.email == "test@example.com" );
    }
  }

  GIVEN( "Invalid characters in JSON" )
  {
    const auto json = R"json({"email":"%%^^$$##@@","data":"test@example.com"})json"sv;

    WHEN( "Parsing from JSON" )
    {
      REQUIRE_THROWS( spt::util::json::unmarshall<punsafe::User>( json ) );
    }
  }
}
