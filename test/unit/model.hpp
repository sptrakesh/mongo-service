//
// Created by Rakesh on 25/05/2023.
//

#pragma once

#include "../../src/common/util/bson.hpp"
#include "../../src/common/util/json/json.hpp"
#include "../../src/common/util/json/json2.hpp"
#include "../../src/common/util/serialise.hpp"
#include "../../src/common/visit_struct/visit_struct_intrusive.hpp"

using std::operator""s;
using std::operator""sv;

namespace spt::util::test::serial
{
  struct NotVisitable
  {
    NotVisitable() = default;
    ~NotVisitable() = default;

    void set( bsoncxx::document::view bson )
    {
      FROM_BSON( std::string, identifier, bson )
      FROM_BSON( int64_t, integer, bson )
    }

    void set( simdjson::ondemand::object& obj )
    {
      FROM_JSON( identifier, obj )
      FROM_JSON( integer, obj )
    }

    std::string identifier;
    int64_t integer;
  };

  inline bsoncxx::types::bson_value::value bson( const NotVisitable& model )
  {
    return {
        bsoncxx::builder::stream::document{} <<
            "identifier" << model.identifier <<
            "integer" << model.integer <<
            bsoncxx::builder::stream::finalize
    };
  }

  inline boost::json::value json( const NotVisitable& model )
  {
    return boost::json::object{ { "identifier"sv, model.identifier }, { "integer"sv, model.integer } };
  }

  inline bool json( std::string_view name, const NotVisitable& model, simdjson::builder::string_builder& builder, bool prefixComma )
  {
    if ( prefixComma ) builder.append_comma();
    builder.escape_and_append_with_quotes( name );
    builder.append_colon();
    builder.start_object();
    builder.append_key_value( "identifier", model.identifier );
    builder.append_comma();
    builder.append_key_value( "integer", model.integer );
    builder.end_object();
    return true;
  }

  inline std::string& fields( const NotVisitable&, std::string& response, const boost::json::object& filter )
  {
    const auto idi = filter.contains( "identifier"sv );
    const auto ii = filter.contains( "integer"sv );
    if ( !idi && !ii ) response.append( "{ identifier integer } " );
    else if ( !idi ) response.append( "{ identifier } " );
    else if ( !ii ) response.append( "{ integer } " );
    return response;
  }

  inline std::string& gql( const NotVisitable& model, std::string& response )
  {
    response.append( "{ identifier: \"" ).append( model.identifier ).
      append( "\" integer: " ).append( std::to_string( model.integer ) ).append( " } " );
    return response;
  }

  inline void set( NotVisitable& field, bsoncxx::types::bson_value::view value )
  {
    field.set( value.get_document().value );
  }

  inline void set( const char*, NotVisitable& field, simdjson::ondemand::value& value )
  {
    auto obj = value.get_object().value();
    field.set( obj );
  }

  struct CustomFields
  {
    inline void set( bsoncxx::document::view bson )
    {
      FROM_BSON_OPT( std::string, "identifier"sv, id, bson )
      FROM_BSON_OPT( bsoncxx::oid, "reference"sv, ref, bson )
    }

    inline void set( simdjson::ondemand::object& obj )
    {
      FROM_JSON_NAME( "identifier", id, obj )
      FROM_JSON_NAME( "reference", ref, obj )
    }

    BEGIN_VISITABLES(CustomFields);
    VISITABLE(std::string, id);
    VISITABLE(bsoncxx::oid, ref);
    END_VISITABLES;
  };

  inline bsoncxx::types::bson_value::value bson( const CustomFields& model )
  {
    return {
        bsoncxx::builder::stream::document{} <<
            "identifier" << model.id <<
            "reference" << model.ref <<
            bsoncxx::builder::stream::finalize
    };
  }

  inline bool json( std::string_view name, const CustomFields& model, simdjson::builder::string_builder& builder, bool prefixComma )
  {
    if ( prefixComma ) builder.append_comma();
    builder.escape_and_append_with_quotes( name );
    builder.append_colon();
    builder.start_object();
    builder.append_key_value( "identifier", model.id );
    builder.append_comma();
    builder.append_key_value( "reference", model.ref.to_string() );
    builder.end_object();
    return true;
  }

  inline boost::json::value json( const CustomFields& model )
  {
    return boost::json::object{ { "identifier"sv, model.id }, { "reference"sv, model.ref.to_string() } };
  }

  inline void set( CustomFields& field, bsoncxx::types::bson_value::view value )
  {
    field.set( value.get_document().value );
  }

  inline void set( const char*, CustomFields& field, simdjson::ondemand::value& value )
  {
    auto obj = value.get_object().value();
    field.set( obj );
  }

  struct Full
  {
    enum class Level : uint8_t { Critical, Warning, Info, Debug, None = 255 };

    struct Nested
    {
      BEGIN_VISITABLES(Nested);
      VISITABLE(std::string, identifier);
      VISITABLE(int32_t, integer);
      VISITABLE(double, number);
      VISITABLE(std::chrono::time_point<std::chrono::system_clock>, date);
      VISITABLE(std::vector<double>, numbers);
      VISITABLE_DIRECT_INIT(Level, level, {Level::None});
      END_VISITABLES;
    };

    BEGIN_VISITABLES(Full);
    VISITABLE(NotVisitable, notVisitable);
    VISITABLE(CustomFields, customFields);
    VISITABLE(std::string, identifier);
    VISITABLE(std::optional<Nested>, nested);
    VISITABLE(std::vector<Nested>, nesteds);
    VISITABLE_DIRECT_INIT(std::shared_ptr<Nested>, nestedp, { nullptr });
    VISITABLE(std::vector<std::string>, strings);
    VISITABLE(std::optional<std::string>, ostring);
    VISITABLE(std::optional<bool>, obool);
    VISITABLE(std::chrono::time_point<std::chrono::system_clock>, time);
    VISITABLE(bsoncxx::oid, id);
    VISITABLE(bool, boolean);
    END_VISITABLES;
  };

  struct Partial
  {
    BEGIN_VISITABLES(Partial);
    VISITABLE(NotVisitable, notVisitable);
    VISITABLE(CustomFields, customFields);
    VISITABLE(std::string, identifier);
    std::string hidden;
    VISITABLE(bsoncxx::oid, id);
    END_VISITABLES;

    inline void populate( bsoncxx::document::view view )
    {
      FROM_BSON( std::string, hidden, view )
    }

    inline void populate( simdjson::ondemand::object& object )
    {
      FROM_JSON( hidden, object )
    }
  };

  inline void populate( const Partial& model, bsoncxx::builder::stream::document& doc )
  {
    if ( !model.hidden.empty() ) doc << "hidden" << model.hidden;
  }

  inline void populate( Partial& model, bsoncxx::document::view view )
  {
    model.populate( view );
  }

  inline void populate( const Partial& model, boost::json::object& object )
  {
    if ( !model.hidden.empty() ) object.emplace( "hidden"sv, model.hidden );
  }

  inline void populate( Partial& model, simdjson::ondemand::object& object )
  {
    model.populate( object );
  }

  struct Property
  {
    BEGIN_VISITABLES(Property);
    VISITABLE(std::string, name);
    VISITABLE(boost::json::value, value);
    END_VISITABLES;
  };

  struct Properties
  {
    BEGIN_VISITABLES(Properties);
    VISITABLE(std::vector<Property>, properties);
    END_VISITABLES;
  };
}
