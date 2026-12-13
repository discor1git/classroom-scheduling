#include "Algorithms.h"

#include <algorithm>  // std::max, std::reverse only (no sorting functions)

namespace {

using Less = bool (*)(const Course&, const Course&);

// Order for COUNT / ENROLLMENTS: finish, then start, then id.
bool byFinish(const Course& a, const Course& b) {
    if (a.finish != b.finish) return a.finish < b.finish;
    if (a.start != b.start) return a.start < b.start;
    return a.id < b.id;
}

// Order for ROOMS: start, then finish, then id.
bool byStart(const Course& a, const Course& b) {
    if (a.start != b.start) return a.start < b.start;
    if (a.finish != b.finish) return a.finish < b.finish;
    return a.id < b.id;
}

// Two courses overlap iff each starts before the other finishes.
// Touching endpoints (finish == start) do NOT overlap.
bool overlaps(const Course& a, const Course& b) {
    return a.start < b.finish && b.start < a.finish;
}

// Merge the sorted ranges [lo,mid) and [mid,hi) of v using buf.
void mergeRanges(std::vector<Course>& v, std::vector<Course>& buf,
                 std::size_t lo, std::size_t mid, std::size_t hi, Less less) {
    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        if (less(v[j], v[i])) buf[k++] = v[j++];
        else buf[k++] = v[i++];
    }
    while (i < mid) buf[k++] = v[i++];
    while (j < hi) buf[k++] = v[j++];
    for (k = lo; k < hi; ++k) v[k] = buf[k];
}

// Base case: ranges of size < 2 are sorted. Otherwise sort both halves
// recursively and merge them.
void sortRange(std::vector<Course>& v, std::vector<Course>& buf,
               std::size_t lo, std::size_t hi, Less less) {
    if (hi - lo < 2) return;
    std::size_t mid = lo + (hi - lo) / 2;
    sortRange(v, buf, lo, mid, less);
    sortRange(v, buf, mid, hi, less);
    mergeRanges(v, buf, lo, mid, hi, less);
}

void mergeSortWith(std::vector<Course>& v, Less less) {
    std::vector<Course> buf(v.size());
    sortRange(v, buf, 0, v.size(), less);
}

// p(j): largest index i < j with finish[i] <= start[j], or -1. Linear scan.
std::vector<int> prevLinear(const std::vector<Course>& c) {
    std::vector<int> p(c.size(), -1);
    for (std::size_t j = 0; j < c.size(); ++j) {
        for (int i = static_cast<int>(j) - 1; i >= 0; --i) {
            if (c[i].finish <= c[j].start) { p[j] = i; break; }
        }
    }
    return p;
}

// Same p(j) by binary search. Finish times are non-decreasing, so the
// indices i < j with finish[i] <= start[j] form a prefix of [0, j).
std::vector<int> prevBinary(const std::vector<Course>& c) {
    std::vector<int> p(c.size(), -1);
    for (std::size_t j = 0; j < c.size(); ++j) {
        std::size_t lo = 0, hi = j;
        while (lo < hi) {
            std::size_t mid = lo + (hi - lo) / 2;
            if (c[mid].finish <= c[j].start) lo = mid + 1;
            else hi = mid;
        }
        p[j] = static_cast<int>(lo) - 1;
    }
    return p;
}

// Shared DP. dp[k] = best total using only the first k courses (indices
// 0..k-1). dp[0] = 0; dp[j+1] = max(dp[j], enroll[j] + dp[p[j]+1]).
// Reconstruction: on a tie the current course is NOT included.
std::vector<Course> solveDP(const std::vector<Course>& c,
                            const std::vector<int>& p) {
    const std::size_t n = c.size();
    std::vector<long long> dp(n + 1, 0);
    for (std::size_t j = 0; j < n; ++j) {
        long long take = c[j].enrollments + dp[p[j] + 1];
        dp[j + 1] = std::max(dp[j], take);
    }
    std::vector<Course> result;
    std::size_t k = n;
    while (k > 0) {
        std::size_t j = k - 1;
        long long take = c[j].enrollments + dp[p[j] + 1];
        if (take > dp[j]) {
            result.push_back(c[j]);
            k = static_cast<std::size_t>(p[j] + 1);
        } else {
            --k;
        }
    }
    std::reverse(result.begin(), result.end());
    return result;
}

}  // namespace

void mergeSort(std::vector<Course>& courses) {
    mergeSortWith(courses, byFinish);
}

void mergeSortByStart(std::vector<Course>& courses) {
    mergeSortWith(courses, byStart);
}

std::vector<Course> selectCourses(const std::vector<Course>& sortedCourses) {
    std::vector<Course> chosen;
    for (const Course& c : sortedCourses) {
        if (chosen.empty() || chosen.back().finish <= c.start) {
            chosen.push_back(c);
        }
    }
    return chosen;
}

std::vector<Course> selectCoursesDP(const std::vector<Course>& sortedCourses) {
    return solveDP(sortedCourses, prevLinear(sortedCourses));
}

std::vector<Course> selectCoursesDPBinary(
    const std::vector<Course>& sortedCourses) {
    return solveDP(sortedCourses, prevBinary(sortedCourses));
}

std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses) {
    std::vector<Course> sorted = courses;
    mergeSortByStart(sorted);
    std::vector<std::vector<Course>> rooms;
    for (const Course& c : sorted) {
        // Free room with the earliest last finish; lowest number on ties.
        int best = -1;
        for (std::size_t r = 0; r < rooms.size(); ++r) {
            int last = rooms[r].back().finish;
            if (last <= c.start &&
                (best < 0 || last < rooms[best].back().finish)) {
                best = static_cast<int>(r);
            }
        }
        if (best < 0) rooms.push_back(std::vector<Course>{c});
        else rooms[best].push_back(c);
    }
    return rooms;
}

// ---- Exhaustive checkers (tests only) -------------------------------------

namespace {

bool subsetValid(const std::vector<Course>& c, unsigned mask) {
    for (std::size_t i = 0; i < c.size(); ++i) {
        if (!(mask & (1u << i))) continue;
        for (std::size_t j = i + 1; j < c.size(); ++j) {
            if ((mask & (1u << j)) && overlaps(c[i], c[j])) return false;
        }
    }
    return true;
}

// Place course i into an existing room or open a new one (new room only as
// the next index, so partitions differing only in room numbers repeat once).
void assignRooms(const std::vector<Course>& c, std::size_t i,
                 std::vector<std::vector<std::size_t>>& rooms,
                 std::size_t& best) {
    if (rooms.size() >= best) return;
    if (i == c.size()) { best = rooms.size(); return; }
    for (std::size_t r = 0; r < rooms.size(); ++r) {
        bool ok = true;
        for (std::size_t k : rooms[r]) {
            if (overlaps(c[k], c[i])) { ok = false; break; }
        }
        if (!ok) continue;
        rooms[r].push_back(i);
        assignRooms(c, i + 1, rooms, best);
        rooms[r].pop_back();
    }
    rooms.push_back(std::vector<std::size_t>{i});
    assignRooms(c, i + 1, rooms, best);
    rooms.pop_back();
}

}  // namespace

std::size_t optimalCountExhaustive(const std::vector<Course>& courses) {
    std::size_t best = 0;
    for (unsigned mask = 0; mask < (1u << courses.size()); ++mask) {
        if (!subsetValid(courses, mask)) continue;
        std::size_t cnt = 0;
        for (std::size_t i = 0; i < courses.size(); ++i)
            if (mask & (1u << i)) ++cnt;
        best = std::max(best, cnt);
    }
    return best;
}

long long optimalEnrollmentsExhaustive(const std::vector<Course>& courses) {
    long long best = 0;
    for (unsigned mask = 0; mask < (1u << courses.size()); ++mask) {
        if (!subsetValid(courses, mask)) continue;
        long long sum = 0;
        for (std::size_t i = 0; i < courses.size(); ++i)
            if (mask & (1u << i)) sum += courses[i].enrollments;
        best = std::max(best, sum);
    }
    return best;
}

std::size_t minClassroomsExhaustive(const std::vector<Course>& courses) {
    if (courses.empty()) return 0;
    std::size_t best = courses.size() + 1;
    std::vector<std::vector<std::size_t>> rooms;
    assignRooms(courses, 0, rooms, best);
    return best;
}
