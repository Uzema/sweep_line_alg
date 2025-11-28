#include <gtest.h>
#include <iostream>
#include "SweepLine.h"

TEST(intersectionNaive, printSegs) {
    SegmentIntersection thing;
    thing.addSegment(Point(0,0), Point(4, 3));
    thing.addSegment(Point(1, 2), Point(4, 1));

    thing.printSegments();
    int seg1 = -1;
    int seg2 = -1;

    bool has_intersected = thing.findIntersectionNaive(seg1, seg2);
    std::cout << seg1 << " " << seg2;
    EXPECT_EQ(true, has_intersected);
}

TEST(intersectionNaive, normalIntersection)
{
    SegmentIntersection thing;
    thing.addSegment(Point(0, 0), Point(4, 3));
    thing.addSegment(Point(1, 2), Point(4, 1));

    thing.printSegments();
    int seg1 = -1;
    int seg2 = -1;

    bool has_intersected = thing.findIntersectionNaive(seg1, seg2);
    std::cout << seg1 << " " << seg2;
    EXPECT_EQ(true, has_intersected);
}

TEST(intersectionNaive, endOfSegmentIntersection) {
    SegmentIntersection thing;
    thing.addSegment(Point(0, 0), Point(5, 0));
    thing.addSegment(Point(1, 0), Point(3, 2));

    //thing.printSegments();
    int seg1 = -1;
    int seg2 = -1;

    bool has_intersected = thing.findIntersectionNaive(seg1, seg2);
    //std::cout << seg1 << " " << seg2;
    EXPECT_EQ(true, has_intersected);
    EXPECT_EQ(0, seg1);
    EXPECT_EQ(1, seg2);
}

TEST(intersectionNaive, doesntIntersect) {
    SegmentIntersection thing;
    thing.addSegment(Point(0, 0), Point(0, 1));
    thing.addSegment(Point(1, 1), Point(1, 1));

    //thing.printSegments();
    int seg1 = -1;
    int seg2 = -1;

    bool has_intersected = thing.findIntersectionNaive(seg1, seg2);
    //std::cout << seg1 << " " << seg2;
    EXPECT_EQ(false, has_intersected);
    EXPECT_EQ(-1, seg1);
    EXPECT_EQ(-1, seg2);
}

TEST(intersectionNaive, test4)
{
    SegmentIntersection thing;
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 6; j++) {
            thing.addSegment(Point(i,j), Point(i+1, j+1));
        }
    }

    thing.printSegments();
    int seg1 = -1;
    int seg2 = -1;

    bool has_intersected = thing.findIntersectionNaive(seg1, seg2);
    // std::cout << seg1 << " " << seg2;
    EXPECT_EQ(true, has_intersected);
    // EXPECT_EQ(-1, seg1);
    // EXPECT_EQ(-1, seg2);
}

TEST(intersectionNaive, singlePointAndSegmentIntersection)
{
    SegmentIntersection thing;
    thing.addSegment(Segment()); // (0, 0)
    thing.addSegment(Point(-1, -1), Point(1, 1));

    //thing.printSegments();
    int seg1 = -1;
    int seg2 = -1;

    bool has_intersected = thing.findIntersectionNaive(seg1, seg2);
    EXPECT_EQ(true, has_intersected);
    EXPECT_EQ(0, seg1);
    EXPECT_EQ(1, seg2);
}