//
// Created by Rakesh on 26/11/2026.
//

#pragma once

#include "../../../api/pool/pool.hpp"
#include "../concept.hpp"
#include "../date.hpp"
#include "unsafestring.hpp"

#if defined __has_include
#if __has_include( "../../../log/NanoLog.hpp" )
#include "../../../log/NanoLog.hpp"
#else
#include <log/NanoLog.hpp>
#endif

#if __has_include( "../magic_enum/magic_enum.hpp" )
#include "../../magic_enum/magic_enum.hpp"
#else
#include <magic_enum/magic_enum.hpp>
#endif

#if __has_include( "../../simdjson/simdjson.h" )
#include "../../simdjson/simdjson.h"
#else
#include <simdjson/simdjson.h>
#endif
#endif

#include <boost/json/value.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/uuid/uuid.hpp>
#include <bsoncxx/oid.hpp>
#include <bsoncxx/types/bson_value/value.hpp>
#include <memory>
#include <set>
#include <vector>


namespace spt::util::json2
{
  /**
   * Add non-visitable fields in the model to the document.  A callback function that library users can implement to
   * fully serialise partially visitable models.
   * @tparam M The partially visitable model type.
   * @param model The model instance to be fully serialised to JSON.
   * @param builder The builder to add non-visitable fields to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the non-visitable fields.
   */
  template <Visitable M>
    requires NotEnumeration<M>
  void populate( const M& model, simdjson::builder::string_builder& builder, bool prefixComma );

  /**
   * This is usually invoked from the {@xrefitem marshall(const M&)} function.  Can also be used if you wish to
   * use user own builder and append the value to it.
   * @tparam M The visitable struct.
   * @param name The name/key of the field to be added to the JSON document.
   * @param model Instance of the visitable struct to convert to a JSON document.
   * @param builder The builder to add the JSON representation of the model to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the appropriate fields.
   * @return True if the model was serialised to JSON, false otherwise.
   */
  template <Visitable M>
    requires NotEnumeration<M>
  [[nodiscard]] bool json( std::string_view name, const M& model, simdjson::builder::string_builder& builder, bool prefixComma );

  /**
   * General implementation for converting a `enum` into a JSON value.
   * @tparam E The scoped enum type to be converted to a JSON value.
   * @param name The name/key of the field to be added to the JSON document.
   * @param model The scoped enum instance to be converted to a JSON value.  Outputs the name of the enumerated value.
   * @param builder The builder to add the JSON representation of the enum to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the appropriate fields.
   * @return True if the model was serialised to JSON, false otherwise.
   */
  template <typename E>
    requires std::is_enum_v<E>
  [[nodiscard]] bool json( std::string_view name, const E& model, simdjson::builder::string_builder& builder, bool prefixComma );

  /**
   * General implementation for converting a reference wrapper model field.
   * @tparam M The visitable type wrapped in a reference wrapper.
   * @param name The name/key of the field to be added to the JSON document.
   * @param model The reference wrapper instance.
   * @param builder The builder to add the JSON representation of the reference wrapper to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the appropriate fields.
   * @return True if the model was serialised to JSON, false otherwise.
   */
  template <Visitable M>
    requires NotEnumeration<M>
  [[nodiscard]] bool json( std::string_view name, const std::reference_wrapper<M>& model, simdjson::builder::string_builder& builder, bool prefixComma );

  /**
   * General implementation for converting a reference wrapper `const` model field.
   * @tparam M The visitable type wrapped in a reference wrapper.
   * @param name The name/key of the field to be added to the JSON document.
   * @param model The reference wrapper instance.
   * @param builder The builder to add the JSON representation of the reference wrapper to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the appropriate fields.
   * @return True if the model was serialised to JSON, false otherwise.
   */
  template <Visitable M>
    requires NotEnumeration<M>
  [[nodiscard]] bool json( std::string_view name, const std::reference_wrapper<const M>& model, simdjson::builder::string_builder& builder, bool prefixComma );

  /**
   * General implementation for converting a set into a JSON array.  For each item in the set delegates
   * to the appropriate {@xrefitem json(std::string_view, const M&, simdjson::builder::string_builder&, bool)} function.
   * @tparam Model The type stored in the set.
   * @param name The name/key of the field to be added to the JSON document.
   * @param items The set to serialise into a JSON array.
   * @param builder The builder to add the JSON representation of the set to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the appropriate fields.
   * @return True if the model was serialised to JSON, false otherwise.
   */
  template <typename Model>
    requires NotEnumeration<Model>
  [[nodiscard]] bool json( std::string_view name, const std::set<Model>& items, simdjson::builder::string_builder& builder, bool prefixComma );

  /**
   * General implementation for converting set of scoped enums to JSON array.
   * @tparam E The scoped enum type.
   * @param name The name/key of the field to be added to the JSON document.
   * @param items The set of enum values to serialise.
   * @param builder The builder to add the JSON representation of the set of enums to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the appropriate fields.
   * @return True if the model was serialised to JSON, false otherwise.
   */
  template <typename E>
    requires std::is_enum_v<E>
  [[nodiscard]] bool json( std::string_view name, const std::set<E>& items, simdjson::builder::string_builder& builder, bool prefixComma );

  /**
   * General implementation for converting a vector into a JSON array.  For each item in the vector delegates
   * to the appropriate {@xrefitem json(std::string_view, const M&, simdjson::builder::string_builder&, bool)} function.
   * @tparam Model The type stored in the vector.
   * @param name The name/key of the field to be added to the JSON document.
   * @param vec The vector to serialise into a JSON array.
   * @param builder The builder to add the JSON representation of the vector to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the appropriate fields.
   * @return True if the model was serialised to JSON, false otherwise.
   */
  template <typename Model>
    requires NotEnumeration<Model>
  [[nodiscard]] bool json( std::string_view name, const std::vector<Model>& vec, simdjson::builder::string_builder& builder, bool prefixComma );

  /**
   * General implementation for converting vector of scoped enums to JSON array.
   * @tparam E The scoped enum type.
   * @param name The name/key of the field to be added to the JSON document.
   * @param items The vector of enum values to serialise.
   * @param builder The builder to add the JSON representation of the vector of enums to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the appropriate fields.
   * @return True if the model was serialised to JSON, false otherwise.
   */
  template <typename E>
    requires std::is_enum_v<E>
  [[nodiscard]] bool json( std::string_view name, const std::vector<E>& items, simdjson::builder::string_builder& builder, bool prefixComma );

  /**
   * General implementation for serialising an optional type.  Delegates to the appropriate
   * {@xrefitem json(std::string_view, const M&, simdjson::builder::string_builder&, bool)}
   * function if the variant is set.
   * @tparam T The type wrapped in the optional.
   * @param name The name/key of the field to be added to the JSON document.
   * @param model The optional instance to be serialised.
   * @param builder The builder to add the JSON representation of the optional to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the appropriate fields.
   * @return True if the model was serialised to JSON, false otherwise.
   */
  template <typename T>
  [[nodiscard]] bool json( std::string_view name, const std::optional<T>& model, simdjson::builder::string_builder& builder, bool prefixComma )
  {
    if ( !model ) return prefixComma;
    return json( name, *model, builder, prefixComma );
  }

  /**
   * General implementation for serialising a shared pointer to type.  Delegates to the appropriate {@xrefitem
   * json(const M&)} function if the shared pointer is valid.
   * @tparam T The type wrapped in the shared pointer.
   * @param name The name/key of the field to be added to the JSON document.
   * @param model The shared pointer instance to be serialised.
   * @param builder The builder to add the JSON representation of the shared pointer to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the appropriate fields.
   * @return True if the model was serialised to JSON, false otherwise.
   */
  template <typename T>
  [[nodiscard]] bool json( std::string_view name, const std::shared_ptr<T>& model, simdjson::builder::string_builder& builder, bool prefixComma )
  {
    if ( !model ) return prefixComma;
    return json( name, *model.get(), builder, prefixComma );
  }

  /**
   * General function for marshalling a class/struct to a JSON document.  Implementation
   * usually only required for *non-visitable* classes/structures.  Implement this function in your own
   * namespace for classes/structures that cannot be automatically serialised.
   * @tparam Model The type of class/structure.
   * @param name The name/key of the field to be added to the JSON document.
   * @param model The instance to convert to a JSON value.
   * @param builder The builder to add the JSON representation of the model to.
   * @param prefixComma A boolean indicating whether to prefix a comma to the builder before adding the appropriate fields.
   * @return True if the model was serialised to JSON, false otherwise.
   */
  template <typename Model>
  [[nodiscard]] bool json( std::string_view name, const Model& model, simdjson::builder::string_builder& builder, bool prefixComma );

  /**
   * Template function to serialise values into a JSON array.
   * @tparam M The visitable struct.
   * @param model Instance of the visitable struct to convert to a JSON representation.
   * @param builder The builder to add the JSON representation of the model to.
   * @return true if data was serialised to the builder, false otherwise.
   */
  template <Visitable M>
    requires NotEnumeration<M>
  [[nodiscard]] bool json( const M& model, simdjson::builder::string_builder& builder );

  /**
   * Concept that represents a serialisable entity.  An entity is serialisable if it is default constructable,
   * visitable and serialisable to JSON.
   * @tparam T The type of the model.
   */
  template <typename T>
  concept Model = requires( T t ) {
    requires std::is_default_constructible_v<T> &&
    visit_struct::traits::is_visitable<T>::value;
  };

  namespace impl
  {
    inline std::unique_ptr<simdjson::builder::string_builder> create()
    {
      return std::make_unique<simdjson::builder::string_builder>( simdjson::builder::string_builder::DEFAULT_INITIAL_CAPACITY );
    };

    struct Pool
    {
      static Pool& instance()
      {
        static Pool instance;
        return instance;
      }

      auto acquire() -> auto
      {
        return pool->acquire();
      }

      Pool( const Pool& ) = delete;
      Pool( Pool&& ) = delete;
      Pool& operator=( const Pool& ) = delete;
      Pool& operator=( Pool&& ) = delete;

    private:
      Pool()
      {
        auto config = mongoservice::pool::Configuration{};
        config.maxIdleTime = std::chrono::seconds{ 31536000 };
        config.maxPoolSize = 1024;
        pool = std::make_unique<mongoservice::pool::Pool<simdjson::builder::string_builder>>( create, config );
      }

      ~Pool() = default;

      std::unique_ptr<mongoservice::pool::Pool<simdjson::builder::string_builder>> pool;
    };
  }

  /**
   * Serialise the visitable model into a JSON document.  Iterates over the visitable fields in the model and
   * adds to the output JSON document.  For partially visitable models, implement the {@xrefitem populate(const M&,
   * simdjson::builder::string_builder&)} function to add the non-visitable fields to the JSON document as appropriate.
   * @tparam M The type of the model.
   * @param model The visitable and serialisable model.
   * @return The JSON representation of the model.
   */
  template <Model M>
  [[nodiscard]] std::string marshall( const M& model )
  {
    auto& pool = impl::Pool::instance();
    auto proxy = pool.acquire();
    auto& builder = *proxy.value();
    builder.clear();

    if ( const auto res = json( model, builder ); !res )
    {
      LOG_WARN << "Serialisation of model " << typeid( M ).name() << " did not produce output";
    }

    return builder;
  }
} // namespace spt::util::json2

template <>
inline bool spt::util::json2::json( std::string_view name, const bool& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const int8_t& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, static_cast<int16_t>( model ) );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const uint8_t& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, static_cast<int16_t>( model ) );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const int16_t& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const uint16_t& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const int32_t& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const uint32_t& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const int64_t& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const float& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const double& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const bsoncxx::oid& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model.to_string() );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const std::string& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( model.empty() ) return prefixComma;
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const std::string_view& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( model.empty() ) return prefixComma;
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const json::UnsafeString& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( model.empty() ) return prefixComma;
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model.value() );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const std::chrono::days& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const std::chrono::hours& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const std::chrono::minutes& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const std::chrono::seconds& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const std::chrono::milliseconds& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const std::chrono::microseconds& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const std::chrono::nanoseconds& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const DateTime& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, isoDateMillis( std::chrono::duration_cast<std::chrono::microseconds>( model.time_since_epoch() ) ) );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const DateTimeMs& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, isoDateMillis( std::chrono::duration_cast<std::chrono::microseconds>( model.time_since_epoch() ) ) );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const DateTimeNs& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, isoDateMillis( std::chrono::duration_cast<std::chrono::microseconds>( model.time_since_epoch() ) ) );
  return true;
}

template <>
inline bool spt::util::json2::json( std::string_view name, const boost::uuids::uuid& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, boost::lexical_cast<std::string>( model ) );
  return true;
}

template <>
bool spt::util::json2::json( std::string_view name, const boost::json::array& model, simdjson::builder::string_builder& builder, bool prefixComma );

template <>
bool spt::util::json2::json( std::string_view name, const boost::json::object& model, simdjson::builder::string_builder& builder, bool prefixComma );

template <>
bool spt::util::json2::json( std::string_view name, const boost::json::value& model, simdjson::builder::string_builder& builder, bool prefixComma );

template <>
bool spt::util::json2::json( std::string_view name, const bsoncxx::array::value& model, simdjson::builder::string_builder& builder, bool prefixComma );

template <>
bool spt::util::json2::json( std::string_view name, const bsoncxx::document::value& model, simdjson::builder::string_builder& builder, bool prefixComma );

template <>
bool spt::util::json2::json( std::string_view name, const bsoncxx::types::bson_value::value& model, simdjson::builder::string_builder& builder, bool prefixComma );

template <spt::util::Visitable M>
  requires spt::util::NotEnumeration<M>
bool spt::util::json2::json( std::string_view name, const M& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( prefixComma ) builder.append_comma();
  builder.escape_and_append_with_quotes( name );
  builder.append_colon();
  return json( model, builder );
}

template <typename E>
  requires std::is_enum_v<E>
bool spt::util::json2::json( std::string_view name, const E& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  auto value = magic_enum::enum_name( model );
  if ( value.empty() ) return prefixComma;
  if ( prefixComma ) builder.append_comma();
  builder.append_key_value( name, value );
  return true;
}

template <spt::util::Visitable M>
  requires spt::util::NotEnumeration<M>
bool spt::util::json2::json( std::string_view name, const std::reference_wrapper<M>& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  return json( name, model.get(), builder, prefixComma );
}

template <spt::util::Visitable M>
  requires spt::util::NotEnumeration<M>
bool spt::util::json2::json( std::string_view name, const std::reference_wrapper<const M>& model, simdjson::builder::string_builder& builder, bool prefixComma )
{
  return json( name, model.get(), builder, prefixComma );
}

template <>
inline bool spt::util::json2::json( const bool& model, simdjson::builder::string_builder& builder )
{
  builder.append( model );
  return true;
}

template <>
inline bool spt::util::json2::json( const int8_t& model, simdjson::builder::string_builder& builder )
{
  builder.append( static_cast<int16_t>( model ) );
  return true;
}

template <>
inline bool spt::util::json2::json( const uint8_t& model, simdjson::builder::string_builder& builder )
{
  builder.append( static_cast<int16_t>( model ) );
  return true;
}

template <>
inline bool spt::util::json2::json( const int16_t& model, simdjson::builder::string_builder& builder )
{
  builder.append( model );
  return true;
}

template <>
inline bool spt::util::json2::json( const uint16_t& model, simdjson::builder::string_builder& builder )
{
  builder.append( model );
  return true;
}

template <>
inline bool spt::util::json2::json( const int32_t& model, simdjson::builder::string_builder& builder )
{
  builder.append( model );
  return true;
}

template <>
inline bool spt::util::json2::json( const uint32_t& model, simdjson::builder::string_builder& builder )
{
  builder.append( model );
  return true;
}

template <>
inline bool spt::util::json2::json( const int64_t& model, simdjson::builder::string_builder& builder )
{
  builder.append( model );
  return true;
}

template <>
inline bool spt::util::json2::json( const float& model, simdjson::builder::string_builder& builder )
{
  builder.append( model );
  return true;
}

template <>
inline bool spt::util::json2::json( const double& model, simdjson::builder::string_builder& builder )
{
  builder.append( model );
  return true;
}

template <>
inline bool spt::util::json2::json( const bsoncxx::oid& model, simdjson::builder::string_builder& builder )
{
  builder.append( model.to_string() );
  return true;
}

template <>
inline bool spt::util::json2::json( const std::string& model, simdjson::builder::string_builder& builder )
{
  if ( model.empty() ) return false;
  builder.append( model );
  return true;
}

template <>
inline bool spt::util::json2::json( const std::string_view& model, simdjson::builder::string_builder& builder )
{
  if ( model.empty() ) return false;
  builder.append( model );
  return true;
}

template <>
inline bool spt::util::json2::json( const json::UnsafeString& model, simdjson::builder::string_builder& builder )
{
  if ( model.empty() ) return false;
  builder.append( model.value() );
  return true;
}

template <>
inline bool spt::util::json2::json( const std::chrono::days& model, simdjson::builder::string_builder& builder )
{
  builder.append( model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( const std::chrono::hours& model, simdjson::builder::string_builder& builder )
{
  builder.append( model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( const std::chrono::minutes& model, simdjson::builder::string_builder& builder )
{
  builder.append( model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( const std::chrono::seconds& model, simdjson::builder::string_builder& builder )
{
  builder.append( model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( const std::chrono::milliseconds& model, simdjson::builder::string_builder& builder )
{
  builder.append( model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( const std::chrono::microseconds& model, simdjson::builder::string_builder& builder )
{
  builder.append( model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( const std::chrono::nanoseconds& model, simdjson::builder::string_builder& builder )
{
  builder.append( model.count() );
  return true;
}

template <>
inline bool spt::util::json2::json( const DateTime& model, simdjson::builder::string_builder& builder )
{
  builder.append( isoDateMillis( std::chrono::duration_cast<std::chrono::microseconds>( model.time_since_epoch() ) ) );
  return true;
}

template <>
inline bool spt::util::json2::json( const DateTimeMs& model, simdjson::builder::string_builder& builder )
{
  builder.append( isoDateMillis( std::chrono::duration_cast<std::chrono::microseconds>( model.time_since_epoch() ) ) );
  return true;
}

template <>
inline bool spt::util::json2::json( const DateTimeNs& model, simdjson::builder::string_builder& builder )
{
  builder.append( isoDateMillis( std::chrono::duration_cast<std::chrono::microseconds>( model.time_since_epoch() ) ) );
  return true;
}

template <spt::util::Visitable M>
  requires spt::util::NotEnumeration<M>
bool spt::util::json2::json( const M& model, simdjson::builder::string_builder& builder )
{
  builder.start_object();

  auto comma = false;
  visit_struct::for_each( model,
    [&builder, &comma]( const char* name, const auto& value )
    {
      comma = json( name, value, builder, comma );
    } );

  if constexpr ( visit_struct::traits::ext::is_fully_visitable<M>() == false ) populate( model, builder, comma );
  builder.end_object();
  return true;
}

template <typename Model>
    requires spt::util::NotEnumeration<Model>
bool spt::util::json2::json( std::string_view name, const std::set<Model>& items, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( items.empty() ) return prefixComma;

  if ( prefixComma ) builder.append_comma();
  builder.escape_and_append_with_quotes( name );
  builder.append_colon();
  builder.start_array();

  auto comma = false;
  for ( const auto& item : items )
  {
    comma = json( item, builder, comma );
  }

  builder.end_array();
  return true;
}

template <typename E>
  requires std::is_enum_v<E>
bool spt::util::json2::json( std::string_view name, const std::set<E>& items, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( items.empty() ) return prefixComma;

  if ( prefixComma ) builder.append_comma();
  builder.escape_and_append_with_quotes( name );
  builder.append_colon();
  builder.start_array();

  auto comma = false;
  for ( const auto e : items )
  {
    if ( const auto value = magic_enum::enum_name( e ); !value.empty() )
    {
      if ( comma ) builder.append_comma();
      builder.append( value );
      comma = true;
    }
  }

  builder.end_array();
}

template <typename Model>
    requires spt::util::NotEnumeration<Model>
bool spt::util::json2::json( std::string_view name, const std::vector<Model>& vec, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( vec.empty() ) return prefixComma;

  if ( prefixComma ) builder.append_comma();
  builder.escape_and_append_with_quotes( name );
  builder.append_colon();
  builder.start_array();

  auto comma = false;
  for ( const auto& item : vec )
  {
    if ( comma ) builder.append_comma();
    comma = json( item, builder );
  }

  builder.end_array();
  return true;
}

template <typename E>
  requires std::is_enum_v<E>
bool spt::util::json2::json( std::string_view name, const std::vector<E>& items, simdjson::builder::string_builder& builder, bool prefixComma )
{
  if ( items.empty() ) return prefixComma;

  if ( prefixComma ) builder.append_comma();
  builder.escape_and_append_with_quotes( name );
  builder.append_colon();
  builder.start_array();

  auto comma = false;
  for ( const auto e : items )
  {
    if ( const auto value = magic_enum::enum_name( e ); !value.empty() )
    {
      if ( comma ) builder.append_comma();
      builder.append( value );
      comma = true;
    }
  }

  builder.end_array();
  return true;
}
