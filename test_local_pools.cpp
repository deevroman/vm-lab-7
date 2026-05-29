#include <iomanip>
#include <iostream>
#include <stdint.h>
#include <string>
#include <stdlib.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <thread>
#include <vector>

#include "pool.hpp"

using namespace std;

static void get_usage(struct rusage& usage)
{
    if (getrusage(RUSAGE_SELF, &usage))
    {
        perror("Cannot get usage");
        exit(EXIT_SUCCESS);
    }
}

struct Node
{
    Node* next;
    unsigned node_id;

    static void* operator new(std::size_t size, Pool<Node>& pool) { return pool.allocate(size); }

    static void operator delete(void* ptr, Pool<Node>& pool) noexcept {}
};

static inline Node* create_list(unsigned n, Pool<Node>* p)
{
    Node* list = nullptr;
    for (unsigned i = 0; i < n; i++)
        list = new (*p) Node({list, i});
    return list;
}

static inline uint64_t sum_list(const Node* list)
{
    uint64_t checksum = 0;
    while (list)
    {
        checksum += static_cast<uint64_t>(list->node_id);
        list = list->next;
    }
    return checksum;
}

constexpr long long int num_threads = 16;

static inline void test(unsigned n)
{
    struct rusage start, finish;
    get_usage(start);


    vector<thread> threads;
    for (auto i = 0; i < num_threads; i++)
    {
        threads.emplace_back(
            [&](int n)
            {
#ifndef BAD_POOL
                const auto p = new Pool<Node>(n * sizeof(Node));
#else
                const auto p = new Pool<Node>(n * sizeof(Node) / 1.5);
#endif
                auto l = create_list(n, p);
                // cout << sum_list(l) << "\n";
#ifdef CLEAN_POOLS
                delete p;
#endif
            },
            n);
    }
    for (auto& t : threads)
    {
        t.join();
    }
    threads.clear();
    get_usage(finish);

    struct timeval diff;
    timersub(&finish.ru_utime, &start.ru_utime, &diff);
    uint64_t time_used = diff.tv_sec * 1000000 + diff.tv_usec;
    cout << "Time used: " << time_used << " usec\n";

    uint64_t mem_used = (finish.ru_maxrss - start.ru_maxrss) * 1024;
    cout << "Memory used: " << mem_used << " bytes\n";

    auto mem_required = num_threads * n * sizeof(Node);
    auto overhead = ((long double)(mem_used) - (long double)(mem_required)) * double(100) / mem_used;
    cout << "Overhead: " << std::fixed << std::setw(4) << std::setprecision(1) << overhead << "%\n";
}

int main(const int argc, const char* argv[])
{
    unsigned n = 10000000;
    if (argc > 1)
        n = static_cast<unsigned>(std::stoul(argv[1]));

    test(n);
    return EXIT_SUCCESS;
}
