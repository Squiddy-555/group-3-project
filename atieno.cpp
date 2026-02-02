#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

const double PI = 3.141592653589793;

class Point {
public:
    double x, y;

    Point(double x = 0, double y = 0) : x(x), y(y) {}
};

class BoundaryLine {
public:
    double bearing;   
    double distance;

    BoundaryLine(double b, double d) : bearing(b), distance(d) {}

    Point computeNextPoint(const Point& start) {
        double rad = bearing * PI / 180.0;
        double dx = distance * sin(rad); 
        double dy = distance * cos(rad); 
        return Point(start.x + dx, start.y + dy);
    }
};

class ParcelPlot {
private:
    vector<BoundaryLine> lines;
    vector<Point> points;

public:
    void addBoundary(double bearing, double distance) {
        lines.emplace_back(bearing, distance);
    }
    void computePlot() {
        points.clear();
        Point current(0, 0);
        points.push_back(current);

        for (auto& line : lines) {
            current = line.computeNextPoint(current);
            points.push_back(current);
        }
    }

    bool isClosed(double tolerance = 0.01) {
        Point start = points.front();
        Point end = points.back();
        return (fabs(start.x - end.x) < tolerance &&
                fabs(start.y - end.y) < tolerance);
    }

    double computeArea() {
        double area = 0.0;
        int n = points.size();

        for (int i = 0; i < n - 1; i++) {
            area += (points[i].x * points[i + 1].y -
                     points[i + 1].x * points[i].y);
        }

        return fabs(area) / 2.0;
    }

    
    void printCoordinates() {
        cout << fixed << setprecision(2);
        cout << "\nPlot Coordinates:\n";
        for (size_t i = 0; i < points.size(); i++) {
            cout << "P" << i << ": (" << points[i].x << ", " << points[i].y << ")\n";
        }
    }

    void drawASCII() {
        const int SIZE = 20;
        char grid[SIZE][SIZE];

        for (int i = 0; i < SIZE; i++)
            for (int j = 0; j < SIZE; j++)
                grid[i][j] = '.';

        for (auto& p : points) {
            int x = int(p.x) + SIZE / 2;
            int y = int(p.y) + SIZE / 2;
            if (x >= 0 && x < SIZE && y >= 0 && y < SIZE)
                grid[SIZE - y - 1][x] = '*';
        }

        cout << "\nASCII Plot:\n";
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++)
                cout << grid[i][j] << " ";
            cout << endl;
        }
    }
};

int main() {
    ParcelPlot plot;

    plot.addBoundary(0, 10);    
    plot.addBoundary(90, 20);   
    plot.addBoundary(180, 10);  
    plot.addBoundary(270, 20);  

    plot.computePlot();
    plot.printCoordinates();

    if (plot.isClosed())
        cout << "\nPlot is CLOSED.\n";
    else
        cout << "\nPlot is NOT CLOSED.\n";

    cout << "Area: " << plot.computeArea() << " square units\n";

    plot.drawASCII();

    return 0;
}
