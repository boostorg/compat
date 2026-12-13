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
#include <thread>
#include <cstdio>

using boost::compat::shared_mutex;
using boost::compat::shared_lock;

static int count = 0;
static shared_mutex sp;

void f( int k, int n )
{
    std::printf( "Thread %d started.\n", k );

    int i = 0;

    for( ;; ++i )
    {
        int oldc;

        {
            shared_lock<shared_mutex> lock( sp );
            if( count >= n ) break;
            oldc = count;
        }

        {
            std::lock_guard<shared_mutex> lock( sp );
            if( count == oldc ) ++count;
        }
    }

    std::printf( "Thread %d finished (%i iterations).\n", k, i );
}

int main()
{
    int const N = 1000000; // total iterations
    int const M = 8;       // threads

    std::thread th[ M ];

    for( int i = 0; i < M; ++i )
    {
        th[ i ] = std::thread( f, i, N );
    }

    for( int i = 0; i < M; ++i )
    {
        th[ i ].join();
    }

    BOOST_TEST_EQ( count, N );

    return boost::report_errors();
}
