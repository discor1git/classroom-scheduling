#ifndef COURSE_H
#define COURSE_H

#include <string>

// One course meeting on a given day. Times are minutes since midnight.
struct Course {
    std::string id;         // unique course name (no spaces)
    int start;              // start time in minutes
    int finish;             // finish time in minutes
    long long enrollments;  // number of registered students (weight)
};

#endif  // COURSE_H
