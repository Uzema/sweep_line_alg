#pragma once
#include <vector>
#include <utility>
#include <iostream>
#include <stdexcept>

#include "AVLTree.h"

struct Point {
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}
};

struct Segment {
    Point p1, p2;
    Segment(const Point &p1 = Point(), const Point &p2 = Point()) : p1(p1), p2(p2) {}
};

class SegmentIntersection {

    std::vector<Segment> segments;
    
    bool onSegment(const Point &a, const Point &b, const Point &c) const 
    {
        return (c.x >= std::min(a.x, b.x) && c.x <= std::max(a.x, b.x) && c.y >= std::min(a.y, b.y) && c.y <= std::max(a.y, b.y));
    }

    // Определение ориентации тройки точек
    int orientation(const Point &a, const Point &b, const Point &c) const
    {
        double val = (b.y - a.y) * (c.x - b.x) - (b.x - a.x) * (c.y - b.y);
        if (val == 0) { // Коллинеарны
            return 0;
        }
        return (val > 0) ? 1 : 2; // 1 - по часовой, 2 - против часовой
    }

    // Проверка пересечения двух отрезков
    bool segmentsIntersect(const Segment &s1, const Segment &s2) const
    {
        Point p1 = s1.p1, q1 = s1.p2;
        Point p2 = s2.p1, q2 = s2.p2;

        // Вычисление ориентаций для всех комбинаций точек
        int o1 = orientation(p1, q1, p2);
        int o2 = orientation(p1, q1, q2);
        int o3 = orientation(p2, q2, p1);
        int o4 = orientation(p2, q2, q1);

        // Общий случай: точки разных ориентаций
        if (o1 != o2 && o3 != o4)
            return true;

        // Частные случаи коллинеарности
        if (o1 == 0 && onSegment(p1, q1, p2))
            return true;
        if (o2 == 0 && onSegment(p1, q1, q2))
            return true;
        if (o3 == 0 && onSegment(p2, q2, p1))
            return true;
        if (o4 == 0 && onSegment(p2, q2, q1))
            return true;

        return false;
    }

public:
    SegmentIntersection() = default;

    SegmentIntersection(const std::vector<Segment> &segs) : segments(segs) {}

    void addSegment(const Segment &segment)
    {
        segments.push_back(segment);
    }

    void addSegment(const Point &p1, const Point &p2)
    {
        segments.emplace_back(p1, p2);
    }

    void clearSegments()
    {
        segments.clear();
    }

    size_t getSegmentCount() const
    {
        return segments.size();
    }

    Segment getSegment(size_t index) const
    {
        if (index < segments.size()) {
            return segments[index];
        }
        throw std::out_of_range("Index out of range");
    }

    // Основной метод: проверка пересечения отрезков
    // Возвращает true если найдено пересечение, и устанавливает номера отрезков s1 и s2
    bool findIntersectionNaive(int &s1, int &s2) const
    {
        int n = segments.size();

        for (int i = 0; i < n - 1; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (segmentsIntersect(segments[i], segments[j])) {
                    s1 = i;
                    s2 = j;
                    return true;
                }
            }
        }
        return false;
    }

    // Перегруженная версия для получения самих отрезков
    bool findIntersectionNaive(Segment &seg1, Segment &seg2) const
    {
        int s1, s2;
        if (findIntersectionNaive(s1, s2))
        {
            seg1 = segments[s1];
            seg2 = segments[s2];
            return true;
        }
        return false;
    }

    bool findIntersectionEffective(int &s1, int &s2) const
    {
        
    }

    // Метод для проверки наличия любого пересечения (без возврата номеров)
    bool hasIntersection() const
    {
        int s1, s2;
        return findIntersectionNaive(s1, s2);
    }

    void printSegments() const
    {
        std::cout << "Segments (" << segments.size() << "):\n";
        for (size_t i = 0; i < segments.size(); ++i)
        {
            std::cout << "  " << i << ": (" << segments[i].p1.x << "," << segments[i].p1.y
                      << ")-(" << segments[i].p2.x << "," << segments[i].p2.y << ")\n";
        }
    }
};