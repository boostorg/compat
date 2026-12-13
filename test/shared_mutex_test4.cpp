// Copyright 2023 Peter Dimov
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/compat/shared_mutex.hpp>
#include <boost/compat/shared_lock.hpp>
#include <mutex>

using boost::compat::shared_mutex;
using boost::compat::shared_lock;

static shared_mutex sp;
static shared_mutex sp2;

int main()
{
    sp.lock();
    sp2.lock_shared();
    sp2.lock_shared();

    sp.unlock();
    sp2.unlock_shared();
    sp2.unlock_shared();

    {
        std::lock_guard<shared_mutex> lock( sp );
        shared_lock<shared_mutex> lock2( sp2 );
        shared_lock<shared_mutex> lock3( sp2 );
    }
}
