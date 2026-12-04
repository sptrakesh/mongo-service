//
// Created by Rakesh on 04/12/2026.
//

#pragma once

#include "../../../api/pool/pool.hpp"

namespace spt::util::json::buffer
{
  struct Buffer
  {
    Buffer() = default;
    ~Buffer() = default;
    Buffer(Buffer&&) = default;
    Buffer& operator=(Buffer&&) = default;

    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;

    std::string& buffer() { return *buf; }

  private:
    std::unique_ptr<std::string> buf{ std::make_unique<std::string>()};
  };

  inline std::unique_ptr<Buffer> create() { return std::make_unique<Buffer>(); };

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
      pool = std::make_unique<mongoservice::pool::Pool<Buffer>>( create, config );
    }

    ~Pool() = default;

    std::unique_ptr<mongoservice::pool::Pool<Buffer>> pool;
  };
}