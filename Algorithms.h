#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <cstddef>
#include <string>
#include <vector>

#include "Course.h"

// Merge sort by (finish, start, id) ascending. Used for COUNT / ENROLLMENTS.
void mergeSort(std::vector<Course>& courses);
// Merge sort by (start, finish, id) ascending. Used for ROOMS.
void mergeSortByStart(std::vector<Course>& courses);

// Greedy: maximum number of non-overlapping courses in one room.
// Input must be sorted by finish order (see mergeSort).
std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses);

// DP: maximum total enrollments in one room (linear scan for p(j)), O(n^2).
// Input must be sorted by finish order (see mergeSort).
std::vector<Course> selectCoursesDP(
    const std::vector<Course>& sortedCourses);

// Same as selectCoursesDP, but p(j) is found by binary search, O(n log n).
std::vector<Course> selectCoursesDPBinary(
    const std::vector<Course>& sortedCourses);

// Greedy: minimum number of rooms; room k is element k-1 of the result.
std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses);

// Brute-force checkers for testing only (at most 5 courses).
std::size_t optimalCountExhaustive(const std::vector<Course>& courses);
std::size_t minClassroomsExhaustive(const std::vector<Course>& courses);
long long optimalEnrollmentsExhaustive(const std::vector<Course>& courses);

#endif  // ALGORITHMS_H
