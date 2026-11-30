//
// Created by Rakesh on 26/11/2026.
//

#include "json2.hpp"

namespace
{
  namespace pjson2
  {
    void json( const boost::json::array& model, simdjson::builder::string_builder& builder );
    void json( const boost::json::object& model, simdjson::builder::string_builder& builder );

    void json( const boost::json::array& model, simdjson::builder::string_builder& builder )
    {
      auto comma = false;
      for ( const auto& item : model )
      {
        switch ( item.kind() )
        {
          using enum boost::json::kind;
        case bool_:
        {
          if ( comma ) builder.append_comma();
          builder.append( item.as_bool() );
          comma = true;
          break;
        }
        case double_:
        {
          if ( comma ) builder.append_comma();
          builder.append( item.as_double() );
          comma = true;
          break;
        }
        case int64:
        {
          if ( comma ) builder.append_comma();
          builder.append( item.as_int64() );
          comma = true;
          break;
        }
        case uint64:
        {
          if ( comma ) builder.append_comma();
          builder.append( item.as_uint64() );
          comma = true;
          break;
        }
        case string:
        {
          auto& val = item.as_string();
          if ( val.empty() ) break;
          if ( comma ) builder.append_comma();
          builder.append( val );
          comma = true;
          break;
        }
        case array:
        {
          auto& val = item.as_array();
          if ( val.empty() ) break;
          if ( comma ) builder.append_comma();

          builder.start_array();
          json( val, builder );
          builder.end_array();
          comma = true;
          break;
        }
        case object:
        {
          auto& val = item.as_object();
          if ( val.empty() ) break;
          if ( comma ) builder.append_comma();

          builder.start_object();
          json( val, builder );
          builder.end_object();
          comma = true;
          break;
        }
        case null:
          comma = false;
          break;
        }
      }
    }

    void json( const boost::json::object& model, simdjson::builder::string_builder& builder )
    {
      auto comma = false;
      for ( const auto& [key, value] : model )
      {
        switch ( value.kind() )
        {
          using enum boost::json::kind;
        case bool_:
        {
          if ( comma ) builder.append_comma();
          builder.append_key_value( key, value.as_bool() );
          comma = true;
          break;
        }
        case double_:
        {
          if ( comma ) builder.append_comma();
          builder.append_key_value( key, value.as_double() );
          comma = true;
          break;
        }
        case int64:
        {
          if ( comma ) builder.append_comma();
          builder.append_key_value( key, value.as_int64() );
          comma = true;
          break;
        }
        case uint64:
        {
          if ( comma ) builder.append_comma();
          builder.append_key_value( key, value.as_uint64() );
          comma = true;
          break;
        }
        case string:
        {
          if ( comma ) builder.append_comma();
          auto& val = value.as_string();
          comma = val.empty();
          if ( !val.empty() ) builder.append_key_value( key, val );
          break;
        }
        case array:
        {
          if ( comma ) builder.append_comma();
          auto& val = value.as_array();
          if ( val.empty() ) continue;
          builder.escape_and_append_with_quotes( key );
          builder.append_colon();
          builder.start_array();
          json( val, builder );
          builder.end_array();
          comma = true;
        }
        case object:
        {
          if ( comma ) builder.append_comma();
          auto& val = value.as_object();
          if ( val.empty() ) continue;
          builder.escape_and_append_with_quotes( key );
          builder.append_colon();
          builder.start_object();
          json( val, builder );
          builder.end_object();
          comma = true;
        }
        case null:
        {
          if ( comma ) builder.append_comma();
          comma = false;
          break;
        }
        }
      }
    }

    void json( bsoncxx::array::view array, simdjson::builder::string_builder& builder );
    void json( bsoncxx::document::view document, simdjson::builder::string_builder& builder );

    void json( bsoncxx::array::view model, simdjson::builder::string_builder& builder )
    {
      builder.start_array();

      auto comma = false;
      for ( const auto& value : model )
      {
        switch ( value.type() )
        {
          using enum bsoncxx::type;
        case k_double:
        {
          if ( comma ) builder.append_comma();
          builder.append( value.get_double().value );
          comma = true;
          break;
        }
        case k_string:
        {
          if ( comma ) builder.append_comma();
          auto v = value.get_string().value;
          comma = v.empty();
          if ( v.empty() ) break;
          builder.append( v );
          break;
        }
        case k_document:
        {
          if ( comma ) builder.append_comma();
          auto view = value.get_document().value;
          if ( const auto n = std::distance( view.begin(), view.end() ); n == 0 )
          {
            comma = false;
            break;
          }
          json( view, builder );
          comma = true;
          break;
        }
        case k_array:
        {
          if ( comma ) builder.append_comma();
          auto view = value.get_array().value;
          if ( const auto n = std::distance( view.begin(), view.end() ); n == 0 )
          {
            comma = false;
            break;
          }
          json( view, builder );
          comma = true;
          break;
        }
        case k_binary:
        {
          if ( comma ) builder.append_comma();
          const auto data = value.get_binary();
          if ( data.sub_type != bsoncxx::binary_sub_type::k_uuid )
          {
            comma = false;
            break;
          }
          auto field = boost::uuids::uuid{};
          std::memcpy( field.data, data.bytes, boost::uuids::uuid::static_size() );
          builder.append( boost::uuids::to_string( field ) );
          comma = true;
          break;
        }
        case k_oid:
        {
          if ( comma ) builder.append_comma();
          builder.append( value.get_oid().value.to_string() );
          comma = true;
          break;
        }
        case k_bool:
        {
          if ( comma ) builder.append_comma();
          builder.append( value.get_bool().value );
          comma = true;
          break;
        }
        case k_date:
        {
          if ( comma ) builder.append_comma();
          builder.append( spt::util::isoDateMillis( value.get_date().value ) );
          comma = true;
          break;
        }
        case k_int32:
        {
          if ( comma ) builder.append_comma();
          builder.append( value.get_int32().value );
          comma = true;
          break;
        }
        case k_int64:
        {
          if ( comma ) builder.append_comma();
          builder.append( value.get_int64().value );
          comma = true;
          break;
        }
        case k_null: break;
        case k_decimal128:
        case k_codewscope:
        case k_symbol:
        case k_maxkey:
        case k_minkey:
        case k_code:
        case k_dbpointer:
        case k_regex:
        case k_timestamp:
        case k_undefined:
        {
          if ( comma ) builder.append_comma();
          comma = false;
          LOG_WARN << "Unsupported type " << bsoncxx::to_string( value.type() );
          break;
        }
        }
      }

      builder.end_array();
    }

    void json( bsoncxx::document::view model, simdjson::builder::string_builder& builder )
    {
      builder.start_object();

      auto comma = false;
      for ( const auto& element : model )
      {
        switch ( element.type() )
        {
          using enum bsoncxx::type;
        case k_double:
        {
          if ( comma ) builder.append_comma();
          builder.append_key_value( element.key(), element.get_double().value );
          comma = true;
          break;
        }
        case k_string:
        {
          if ( comma ) builder.append_comma();
          if ( auto v = element.get_string().value; !v.empty() )
          {
            builder.append_key_value( element.key(), v );
            comma = true;
          }
          else comma = false;
          break;
        }
        case k_document:
        {
          if ( comma ) builder.append_comma();
          auto view = element.get_document().value;
          if ( const auto dist = std::distance( view.begin(), view.end() ); dist > 0 )
          {
            builder.escape_and_append_with_quotes( element.key() );
            builder.append_colon();
            json( view, builder );
            comma = true;
          }
          else comma = false;
          break;
        }
        case k_array:
        {
          if ( comma ) builder.append_comma();
          auto view = element.get_array().value;
          if ( const auto dist = std::distance( view.begin(), view.end() ); dist > 0 )
          {
            builder.escape_and_append_with_quotes( element.key() );
            builder.append_colon();
            json( view, builder );
            comma = true;
          }
          else comma = false;
          break;
        }
        case k_oid:
        {
          if ( comma ) builder.append_comma();
          builder.append_key_value( element.key(), element.get_oid().value.to_string() );
          comma = true;
          break;
        }
        case k_bool:
        {
          if ( comma ) builder.append_comma();
          builder.append_key_value( element.key(), element.get_bool().value );
          comma = true;
          break;
        }
        case k_date:
        {
          if ( comma ) builder.append_comma();
          builder.append_key_value( element.key(), spt::util::isoDateMillis( element.get_date().value ) );
          comma = true;
          break;
        }
        case k_int32:
        {
          if ( comma ) builder.append_comma();
          builder.append_key_value( element.key(), element.get_int32().value );
          comma = true;
          break;
        }
        case k_int64:
        {
          if ( comma ) builder.append_comma();
          builder.append_key_value( element.key(), element.get_int64().value );
          comma = true;
          break;
        }
        case k_null:
        {
          if ( comma ) builder.append_comma();
          comma = false;
          break;
        }
        case k_decimal128:
        case k_timestamp:
        case k_binary:
        case k_regex:
        case k_dbpointer:
        case k_code:
        case k_symbol:
        case k_codewscope:
        case k_undefined:
        case k_maxkey:
        case k_minkey:
        {
          if ( comma ) builder.append_comma();
          comma = false;
          LOG_WARN << "Unsupported BSON type: " << bsoncxx::to_string( element.type() );
          break;
        }
        }
      }

      builder.end_object();
    }

    [[nodiscard]] bool json( std::string_view name, bsoncxx::array::view model, simdjson::builder::string_builder& builder )
    {
      const auto num = std::distance( model.cbegin(), model.cend() );
      if ( num == 0 ) return false;

      builder.escape_and_append_with_quotes( name );
      builder.append_colon();
      json( model, builder );
      return true;
    }

    [[nodiscard]] bool json( std::string_view name, bsoncxx::document::view model, simdjson::builder::string_builder& builder )
    {
      const auto num = std::distance( model.cbegin(), model.cend() );
      if ( num == 0 ) return false;

      builder.escape_and_append_with_quotes( name );
      builder.append_colon();
      json( model, builder );
      return true;
    }
  }
}

template <>
bool spt::util::json2::json( std::string_view name, const boost::json::array& model, simdjson::builder::string_builder& builder )
{
  if ( model.empty() ) return false;

  builder.escape_and_append_with_quotes( name );
  builder.append_colon();
  builder.start_array();
  pjson2::json( model, builder );
  builder.end_array();
  return true;
}

template <>
bool spt::util::json2::json( std::string_view name, const boost::json::object& model, simdjson::builder::string_builder& builder )
{
  if ( model.empty() ) return false;

  builder.escape_and_append_with_quotes( name );
  builder.append_colon();
  builder.start_object();
  pjson2::json( model, builder );
  builder.end_object();
  return true;
}

template <>
bool spt::util::json2::json( std::string_view name, const boost::json::value& model, simdjson::builder::string_builder& builder )
{
  switch ( model.kind() )
  {
    using enum boost::json::kind;
    case array: return json( name, model.as_array(), builder );
    case object: return json( name, model.as_object(), builder );
    case string:
    {
      if ( model.as_string().empty() ) return false;
      builder.append_key_value( name, model.as_string() );
      return true;
    }
    case bool_:
    {
      builder.append_key_value( name, model.as_bool() );
      return true;
    }
    case int64:
    {
      builder.append_key_value( name, model.as_int64() );
      return true;
    }
    case uint64:
    {
      builder.append_key_value( name, model.as_uint64() );
      return true;
    }
    case double_:
    {
      builder.append_key_value( name, model.as_double() );
      return true;
    }
    case null: return false;
  }
}

template <>
bool spt::util::json2::json( std::string_view name, const bsoncxx::array::value& model, simdjson::builder::string_builder& builder )
{
  return pjson2::json( name, model.view(), builder );
}

template <>
bool spt::util::json2::json( std::string_view name, const bsoncxx::document::value& model, simdjson::builder::string_builder& builder )
{
  return pjson2::json( name, model.view(), builder );
}

template <>
bool spt::util::json2::json( std::string_view name, const bsoncxx::types::bson_value::value& model, simdjson::builder::string_builder& builder )
{
  auto view = model.view();
  switch ( view.type() )
  {
    using enum bsoncxx::type;
  case k_bool:
  {
    builder.append_key_value( name, view.get_bool().value );
    return true;
  }
  case k_int32:
  {
    builder.append_key_value( name, view.get_int32().value );
    return true;
  }
  case k_int64:
  {
    builder.append_key_value( name, view.get_int64().value );
    return true;
  }
  case k_double:
  {
    builder.append_key_value( name, view.get_double().value );
    return true;
  }
  case k_string:
  {
    auto v = view.get_string().value;
    if ( !v.empty() ) builder.append_key_value( name, v );
    return !v.empty();
  }
  case k_oid:
  {
    builder.append_key_value( name, view.get_oid().value.to_string() );
    return true;
  }
  case k_date:
  {
    builder.append_key_value( name, isoDateMillis( view.get_date().value ) );
    return true;
  }
  case k_array: return pjson2::json( name, view.get_array().value, builder );
  case k_document: return pjson2::json( name, view.get_document().value, builder );
  case k_null: return false;
  case k_binary:
  case k_undefined:
  case k_regex:
  case k_dbpointer:
  case k_code:
  case k_symbol:
  case k_codewscope:
  case k_timestamp:
  case k_decimal128:
  case k_maxkey:
  case k_minkey:
    LOG_WARN << "Unsupported BSON type: {}" << bsoncxx::to_string( view.type() );
    return false;
  }
}
