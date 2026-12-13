// Copyright 2023, 2026 Peter Dimov
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#if defined(_MSC_VER) && _MSC_VER < 1910
# pragma warning( disable: 4592 ) // symbol will be dynamically initialized (implementation limitation)
#endif

#include <boost/compat/shared_mutex.hpp>
#include <boost/core/lightweight_test.hpp>
#include <mutex>

using boost::compat::shared_mutex;

static shared_mutex sp;
static shared_mutex sp2;

int main()
{
    BOOST_TEST( sp.try_lock() );
    BOOST_TEST( !sp.try_lock() );
    BOOST_TEST( sp2.try_lock() );
    BOOST_TEST( !sp.try_lock() );
    BOOST_TEST( !sp2.try_lock() );
    sp.unlock();
    sp2.unlock();

    sp.lock();
    BOOST_TEST( !sp.try_lock() );
    sp2.lock();
    BOOST_TEST( !sp.try_lock() );
    BOOST_TEST( !sp2.try_lock() );
    sp.unlock();
    sp2.unlock();

    {
        std::lock_guard<shared_mutex> lock( sp );
        BOOST_TEST( !sp.try_lock() );
        std::lock_guard<shared_mutex> lock2( sp2 );
        BOOST_TEST( !sp.try_lock() );
        BOOST_TEST( !sp2.try_lock() );
    }

    return boost::report_errors();
}
