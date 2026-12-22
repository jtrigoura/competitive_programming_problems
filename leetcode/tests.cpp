#include <iostream>

#include "0019_remove_nth_from_end.hpp"
#include "0232_queue_using_stacks.hpp"
#include "0236_lowest_common_ancestor.hpp"
#include "0572_subtree_of_another_tree.hpp"
#include "0733_flood_fill.hpp"
#include "1360_days_between_dates.hpp"
#include "3133_minimum_array_end.hpp"

static int failures = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cout << "FAILED line " << __LINE__ << ": " #condition "\n"; \
            ++failures;                                                      \
        }                                                                    \
    } while (false)

static std::vector<int> removeNth(const std::vector<int>& values, int n)
{
    ListNode* head = nullptr;
    for (auto it = values.rbegin(); it != values.rend(); ++it)
        head = new ListNode { *it, head };
    head = removeNthFromEnd(head, n);
    std::vector<int> out;
    while (head) {
        out.push_back(head->val);
        ListNode* next = head->next;
        delete head;
        head = next;
    }
    return out;
}

static long long minEndBruteForce(int n, int x)
{
    long long value = x;
    while (--n > 0)
        do
            ++value;
        while ((value & x) != x);
    return value;
}

int main()
{
    CHECK((removeNth({ 1, 2, 3, 4, 5 }, 2) == std::vector { 1, 2, 3, 5 }));
    CHECK((removeNth({ 1, 2 }, 2) == std::vector { 2 }));
    CHECK(removeNth({ 1 }, 1).empty());

    MyQueue queue;
    queue.push(1);
    queue.push(2);
    CHECK(queue.peek() == 1 && queue.pop() == 1);
    queue.push(3);
    CHECK(queue.pop() == 2 && queue.pop() == 3 && queue.empty());

    TreeNode four { 4 }, five { 5 }, two { 2, &four, &five }, three { 3 }, one { 1, &two, &three };
    CHECK(lowestCommonAncestor(&one, &four, &five) == &two);
    CHECK(lowestCommonAncestor(&one, &four, &three) == &one);
    CHECK(lowestCommonAncestor(&one, &two, &four) == &two);

    TreeNode leafA { 4 }, leafB { 5 }, same { 2, &leafA, &leafB }, partial { 2, &leafA };
    CHECK(isSubtree(&one, &same));
    CHECK(!isSubtree(&one, &partial));

    CHECK((floodFill({ { 1, 1, 1 }, { 1, 1, 0 }, { 1, 0, 1 } }, 1, 1, 2)
        == Image { { 2, 2, 2 }, { 2, 2, 0 }, { 2, 0, 1 } }));
    CHECK((floodFill({ { 0, 0 } }, 0, 0, 0) == Image { { 0, 0 } }));

    CHECK(daysBetweenDates("2019-06-29", "2019-06-30") == 1);
    CHECK(daysBetweenDates("2020-01-15", "2019-12-31") == 15);
    CHECK(daysBetweenDates("2100-02-28", "2100-03-01") == 1);
    CHECK(daysBetweenDates("2000-02-28", "2000-03-01") == 2);

    for (int x = 1; x <= 40; ++x)
        for (int n = 1; n <= 40; ++n)
            CHECK(minEnd(n, x) == minEndBruteForce(n, x));

    std::cout << (failures == 0 ? "All tests passed\n" : "Some tests failed\n");
    return failures == 0 ? 0 : 1;
}
