// Copyright 2023, 2026 Peter Dimov
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#if defined(_MSC_VER) && _MSC_VER < 1910
# pragma warning( disable: 4592 ) // symbol will be dynamically initialized (implementation limitation)
#endif

#include <boost/compat/shared_mutex.hpp>
#include <boost/compat/shared_lock.hpp>
#include <boost/core/lightweight_test.hpp>
#include <mutex>

using boost::compat::shared_mutex;
using boost::compat::shared_lock;

static shared_mutex sp;

int main()
{
    {
        BOOST_TEST( sp.try_lock_shared() );
        BOOST_TEST( sp.try_lock_shared() );
        sp.unlock_shared();
        sp.unlock_shared();
    }

    {
        BOOST_TEST( sp.try_lock() );
        BOOST_TEST( !sp.try_lock_shared() );
        sp.unlock();
    }

    {
        std::lock_guard<shared_mutex> lock( sp );
        BOOST_TEST( !sp.try_lock_shared() );
    }

    {
        shared_lock<shared_mutex> lock( sp );
        BOOST_TEST( !sp.try_lock() );
        BOOST_TEST( sp.try_lock_shared() );
        sp.unlock_shared();
    }

    return boost::report_errors();
}
