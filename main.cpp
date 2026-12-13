#include <iostream>
#include <vector>

#include "Algorithms.h"
#include "Course.h"

namespace {

void printCourse(const Course& c) {
    std::cout << c.id << ' ' << c.start << ' ' << c.finish << ' '
              << c.enrollments << '\n';
}

void printSelection(const std::vector<Course>& list) {
    long long total = 0;
    for (const Course& c : list) total += c.enrollments;
    std::cout << list.size() << ' ' << total << '\n';
    for (const Course& c : list) printCourse(c);
}

}  // namespace

int main() {
    int n = 0;
    if (!(std::cin >> n)) n = 0;
    std::vector<Course> original;
    for (int i = 0; i < n; ++i) {
        Course c;
        std::cin >> c.id >> c.start >> c.finish >> c.enrollments;
        original.push_back(c);
    }

    std::vector<Course> byFin = original;  // copy; original stays untouched
    mergeSort(byFin);
    std::vector<Course> countResult = selectCourses(byFin);
    std::vector<Course> dpResult = selectCoursesDP(byFin);
    std::vector<std::vector<Course>> rooms = allocateClassrooms(original);

    std::cout << "COUNT\n";
    printSelection(countResult);
    std::cout << "ROOMS\n" << rooms.size() << '\n';
    for (std::size_t r = 0; r < rooms.size(); ++r) {
        for (const Course& c : rooms[r]) {
            std::cout << (r + 1) << ' ';
            printCourse(c);
        }
    }
    std::cout << "ENROLLMENTS\n";
    printSelection(dpResult);
    return 0;
}
