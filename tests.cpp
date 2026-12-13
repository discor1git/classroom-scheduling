#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <random>
#include <set>
#include <string>
#include <vector>

#include "Algorithms.h"
#include "Course.h"

namespace {

using Courses = std::vector<Course>;

bool overlap(const Course& a, const Course& b) {
    return a.start < b.finish && b.start < a.finish;
}

bool sameCourse(const Course& a, const Course& b) {
    return a.id == b.id && a.start == b.start && a.finish == b.finish &&
           a.enrollments == b.enrollments;
}

// True if no two courses in the list overlap.
bool noOverlap(const Courses& v) {
    for (size_t i = 0; i < v.size(); ++i)
        for (size_t j = i + 1; j < v.size(); ++j)
            if (overlap(v[i], v[j])) return false;
    return true;
}

// True if every course in sub appears in all (by id and all fields), once.
bool subsetOf(const Courses& sub, const Courses& all) {
    std::set<std::string> seen;
    for (const Course& c : sub) {
        if (!seen.insert(c.id).second) return false;
        bool found = false;
        for (const Course& d : all) found = found || sameCourse(c, d);
        if (!found) return false;
    }
    return true;
}

long long total(const Courses& v) {
    long long s = 0;
    for (const Course& c : v) s += c.enrollments;
    return s;
}

bool sortedByFinishOrder(const Courses& v) {
    for (size_t i = 1; i < v.size(); ++i) {
        const Course& a = v[i - 1];
        const Course& b = v[i];
        if (a.finish != b.finish) { if (a.finish > b.finish) return false; }
        else if (a.start != b.start) { if (a.start > b.start) return false; }
        else if (a.id > b.id) return false;
    }
    return true;
}

// Valid allocation: every input course exactly once, no overlap in a room.
bool validRooms(const std::vector<Courses>& rooms, const Courses& all) {
    Courses flat;
    for (const Courses& r : rooms) {
        if (r.empty() || !noOverlap(r)) return false;
        for (size_t i = 1; i < r.size(); ++i)
            if (r[i - 1].finish > r[i].start) return false;  // time order
        flat.insert(flat.end(), r.begin(), r.end());
    }
    return flat.size() == all.size() && subsetOf(flat, all);
}

Courses randomCourses(std::mt19937& rng, int n) {
    Courses v;
    std::uniform_int_distribution<int> t(0, 8), len(1, 5), w(1, 10);
    for (int i = 0; i < n; ++i) {
        int s = t(rng);
        v.push_back({"C" + std::to_string(i), s, s + len(rng), w(rng)});
    }
    return v;
}

Courses sortedCopy(Courses v) { mergeSort(v); return v; }

}  // namespace

TEST_CASE("mergeSort orders by finish, start, id") {
    Courses v = {{"b", 5, 10, 1}, {"a", 5, 10, 2}, {"z", 0, 10, 3},
                 {"c", 1, 4, 4}};
    mergeSort(v);
    REQUIRE(v.size() == 4);
    CHECK(v[0].id == "c");
    CHECK(v[1].id == "z");
    CHECK(v[2].id == "a");
    CHECK(v[3].id == "b");
    CHECK(v[3].enrollments == 1);  // fields unchanged
}

TEST_CASE("mergeSortByStart orders by start, finish, id") {
    Courses v = {{"b", 5, 10, 1}, {"a", 5, 10, 2}, {"z", 0, 20, 3},
                 {"c", 5, 7, 4}};
    mergeSortByStart(v);
    CHECK(v[0].id == "z");
    CHECK(v[1].id == "c");
    CHECK(v[2].id == "a");
    CHECK(v[3].id == "b");
}

TEST_CASE("empty input") {
    Courses e;
    CHECK(selectCourses(e).empty());
    CHECK(selectCoursesDP(e).empty());
    CHECK(selectCoursesDPBinary(e).empty());
    CHECK(allocateClassrooms(e).empty());
    CHECK(optimalCountExhaustive(e) == 0);
    CHECK(minClassroomsExhaustive(e) == 0);
    CHECK(optimalEnrollmentsExhaustive(e) == 0);
}

TEST_CASE("assignment sample") {
    Courses in = {{"Algorithms", 540, 600, 4},
                  {"Databases", 600, 660, 4},
                  {"Operating_Systems", 540, 660, 11}};
    Courses s = sortedCopy(in);
    Courses cnt = selectCourses(s);
    REQUIRE(cnt.size() == 2);
    CHECK(cnt[0].id == "Algorithms");
    CHECK(cnt[1].id == "Databases");
    Courses dp = selectCoursesDP(s);
    REQUIRE(dp.size() == 1);
    CHECK(dp[0].id == "Operating_Systems");
    auto rooms = allocateClassrooms(in);
    REQUIRE(rooms.size() == 2);
    CHECK(rooms[0].size() == 2);
    CHECK(rooms[1][0].id == "Operating_Systems");
    CHECK(in[0].id == "Algorithms");  // input not modified
}

TEST_CASE("touching endpoints do not overlap") {
    Courses in = {{"A", 0, 10, 1}, {"B", 10, 20, 1}};
    CHECK(selectCourses(sortedCopy(in)).size() == 2);
    CHECK(allocateClassrooms(in).size() == 1);
}

TEST_CASE("ties: DP excludes the course on equal totals") {
    Courses in = {{"B", 60, 120, 5}, {"A", 60, 120, 5},
                  {"D", 120, 180, 3}, {"C", 120, 180, 3}};
    Courses dp = selectCoursesDP(sortedCopy(in));
    REQUIRE(dp.size() == 2);
    CHECK(dp[0].id == "A");
    CHECK(dp[1].id == "C");
    auto rooms = allocateClassrooms(in);
    REQUIRE(rooms.size() == 2);
    CHECK(rooms[0][1].id == "C");  // lowest-numbered free room on a tie
    CHECK(rooms[1][1].id == "D");
}

TEST_CASE("greedy by finish beats the wrong rule 'earliest start'") {
    // Earliest-start picks Long and then nothing else: 1 course.
    Courses in = {{"Long", 0, 100, 1}, {"S1", 10, 20, 1}, {"S2", 30, 40, 1}};
    CHECK(selectCourses(sortedCopy(in)).size() == 2);
    CHECK(optimalCountExhaustive(in) == 2);
}

TEST_CASE("finish-time greedy is not optimal for enrollments") {
    Courses in = {{"A", 0, 10, 1}, {"B", 0, 12, 100}};
    Courses s = sortedCopy(in);
    CHECK(selectCourses(s).size() == 1);
    CHECK(selectCourses(s)[0].id == "A");  // 1 enrollment only
    CHECK(total(selectCoursesDP(s)) == 100);
}

// Audit task: the faulty pseudo-code sets p[j] = j-1 or -1, checking only
// the immediate predecessor. Sorted by finish: X(0,10), Y(5,15), Z(10,20).
// Correct p = [-1, -1, 0]; faulty p = [-1, -1, -1] because Y overlaps Z.
// The faulty DP would give max(5, 1, 5) = 5; the correct optimum is X+Z = 10.
TEST_CASE("audit: p(j) must scan back past an overlapping predecessor") {
    Courses in = {{"X", 0, 10, 5}, {"Y", 5, 15, 1}, {"Z", 10, 20, 5}};
    Courses s = sortedCopy(in);
    REQUIRE(s[0].id == "X");
    REQUIRE(s[1].id == "Y");
    REQUIRE(s[2].id == "Z");
    for (Courses r : {selectCoursesDP(s), selectCoursesDPBinary(s)}) {
        CHECK(total(r) == 10);
        REQUIRE(r.size() == 2);
        CHECK(r[0].id == "X");
        CHECK(r[1].id == "Z");
    }
    CHECK(optimalEnrollmentsExhaustive(in) == 10);
}

TEST_CASE("DP rejects overlapping choices and returns the original records") {
    Courses in = {{"A", 0, 6, 7}, {"B", 5, 9, 8}, {"C", 6, 12, 5},
                  {"D", 9, 14, 4}};
    Courses r = selectCoursesDP(sortedCopy(in));
    CHECK(noOverlap(r));
    CHECK(subsetOf(r, in));
    CHECK(total(r) == optimalEnrollmentsExhaustive(in));
}

TEST_CASE("random small inputs agree with exhaustive search") {
    std::mt19937 rng(12345);  // fixed seed: reproducible
    for (int iter = 0; iter < 3000; ++iter) {
        int n = static_cast<int>(rng() % 6);  // 0..5
        Courses in = randomCourses(rng, n);
        Courses copy = in;
        Courses s = sortedCopy(in);
        CHECK(sortedByFinishOrder(s));
        CHECK(s.size() == in.size());

        Courses g = selectCourses(s);
        CHECK(noOverlap(g));
        CHECK(subsetOf(g, in));
        CHECK(g.size() == optimalCountExhaustive(in));

        Courses d = selectCoursesDP(s);
        Courses db = selectCoursesDPBinary(s);
        CHECK(noOverlap(d));
        CHECK(subsetOf(d, in));
        CHECK(total(d) == optimalEnrollmentsExhaustive(in));
        CHECK(d.size() == db.size());
        CHECK(total(db) == total(d));

        auto rooms = allocateClassrooms(in);
        CHECK(validRooms(rooms, in));
        CHECK(rooms.size() == minClassroomsExhaustive(in));
        for (size_t i = 0; i < in.size(); ++i)  // input unchanged
            CHECK(sameCourse(in[i], copy[i]));
    }
}

TEST_CASE("DP linear and binary versions agree on larger inputs") {
    std::mt19937 rng(777);
    for (int iter = 0; iter < 200; ++iter) {
        Courses in = randomCourses(rng, 60);
        Courses s = sortedCopy(in);
        Courses a = selectCoursesDP(s), b = selectCoursesDPBinary(s);
        CHECK(total(a) == total(b));
        CHECK(noOverlap(a));
        CHECK(validRooms(allocateClassrooms(in), in));
    }
}
