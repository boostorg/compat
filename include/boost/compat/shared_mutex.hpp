#ifndef BOOST_COMPAT_SHARED_MUTEX_HPP_INCLUDED
#define BOOST_COMPAT_SHARED_MUTEX_HPP_INCLUDED

// Copyright 2026 Peter Dimov
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/assert.hpp>
#include <mutex>
#include <condition_variable>
#include <cstdint>

namespace boost {
namespace compat {

// Based on Howard Hinnant's reference implementation in
// https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2007/n2406.html#shared_mutex_imp

class shared_mutex
{
private:

    static constexpr std::uint32_t writer_entered_mask = 1u << 31; // 0x8000'0000
    static constexpr std::uint32_t reader_count_mask = writer_entered_mask - 1; // 0x7FFF'FFFF

    std::uint32_t state_ = 0;

    std::mutex mx_;
    std::condition_variable gate1_, gate2_;

public:

    shared_mutex() = default;
    ~shared_mutex() = default;

    shared_mutex( shared_mutex const& ) = delete;
    shared_mutex& operator=( shared_mutex const& ) = delete;

    void lock()
    {
        std::unique_lock<std::mutex> lock( mx_ );

        while( state_ & writer_entered_mask )
        {
            gate1_.wait( lock );
        }

        state_ |= writer_entered_mask;

        while( state_ & reader_count_mask )
        {
            gate2_.wait( lock );
        }
    }

    bool try_lock()
    {
        std::unique_lock<std::mutex> lock( mx_, std::try_to_lock );

        if( lock.owns_lock() && state_ == 0 )
        {
            state_ = writer_entered_mask;
            return true;
        }

        return false;
    }

    void unlock()
    {
        {
            std::lock_guard<std::mutex> lock( mx_ );

            BOOST_ASSERT( state_ == writer_entered_mask );

            state_ = 0;
        }

        gate1_.notify_all();
    }

    void lock_shared()
    {
        std::unique_lock<std::mutex> lock( mx_ );

        // either bit 31 set, or reader count is max
        while( state_ >= reader_count_mask )
        {
            gate1_.wait( lock );
        }

        ++state_;
    }

    bool try_lock_shared()
    {
        std::unique_lock<std::mutex> lock( mx_, std::try_to_lock );

        if( lock.owns_lock() && state_ < reader_count_mask )
        {
            ++state_;
            return true;
        }

        return false;
    }

    void unlock_shared()
    {
        std::lock_guard<std::mutex> lock( mx_ );

        BOOST_ASSERT( ( state_ & reader_count_mask ) != 0 );

        --state_;

        if( state_ == writer_entered_mask )
        {
            gate2_.notify_one();
        }
        else if( state_ == reader_count_mask - 1 )
        {
            gate1_.notify_one();
        }
    }
};

} // namespace compat
} // namespace boost

#endif // BOOST_COMPAT_SHARED_MUTEX_HPP_INCLUDED
