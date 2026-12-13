const long double EPS = 1e-10;

bool ldequal(long double a, long double b)
{
	return abs(a - b) < EPS;
}

struct Point {
	long double x;
	long double y;

	Point &operator+=(Point p) {
		x += p.x;
		y += p.y;
		return *this;
	}
	Point &operator-=(Point p) {
		x -= p.x;
		y -= p.y;
		return *this;
	}
	Point &operator*=(long double k) {
		x *= k;
		y *= k;
		return *this;
	}
	Point &operator/=(long double k) {
		x /= k;
		y /= k;
		return *this;
	}
};

Point operator+(Point a, Point b)
{
	return Point(a) += b;
}
Point operator-(Point a, Point b)
{
	return Point(a) -= b;
}
Point operator*(Point a, long double k)
{
	return Point(a) *= k;
}
Point operator*(long double k, Point a)
{
	return Point(a) *= k;
}
Point operator/(Point a, long double &k)
{
	return Point(a) /= k;
}
Point operator-(Point a)
{
	return a * (-1);
}

bool operator==(Point a, Point b)
{
	return ldequal(a.x, b.x) && ldequal(a.y, b.y);
}
bool operator!=(Point a, Point b)
{
	return !(a == b);
}
bool operator<(Point a, Point b)
{
	return a != b && (ldequal(a.x, b.x) ? a.y < b.y : a.x < b.x);
}
bool operator>(Point a, Point b)
{
	return a != b && (ldequal(a.x, b.x) ? a.y < b.y : a.x < b.x);
}
bool operator<=(Point a, Point b)
{
	return a == b || a < b;
}
bool operator>=(Point a, Point b)
{
	return a == b || a > b;
}

using Vector = Point;

long double norm(Vector a)
{
	return a.x * a.x + a.y * a.y;
}
long double abs(Vector a)
{
	return sqrt(norm(a));
}
long double dot(Vector a, Vector b)
{
	return a.x * b.x + a.y * b.y;
}
long double cross(Vector a, Vector b)
{
	return a.x * b.y - a.y * b.x;
}

struct Segment {
	Point p1, p2;
};

using Line = Segment;

bool is_parallel(Vector a, Vector b)
{
	return ldequal(cross(a, b), 0);
}
bool is_parallel(Line a, Line b)
{
	return is_parallel(a.p1 - a.p2, b.p1 - b.p2);
}
bool is_orthogonal(Vector a, Vector b)
{
	return ldequal(dot(a, b), 0);
}
bool is_orthogonal(Line a, Line b)
{
	return is_orthogonal(a.p1 - a.p2, b.p1 - b.p2);
}

Point project(Line l, Point p)
{
	Vector p1 = l.p1;
	Vector p2 = l.p2;
	return p1 + dot(p - p1, p2 - p1) / norm(p2 - p1) * (p2 - p1);
}
Point reflect(Line l, Point p)
{
	return p + (project(l, p) - p) * 2;
}

static const int COUNTER_CLOCKWISE = 1;
static const int CLOCKWISE = -1;
static const int ONLINE_BACK = 2;
static const int ONLINE_FRONT = -2;
static const int ON_SEGMENT = 0;

int ccw(Point p0, Point p1, Point p2)
{
	Vector a = p1 - p0;
	Vector b = p2 - p0;
	if (cross(a, b) > EPS) return COUNTER_CLOCKWISE;
	if (cross(a, b) < -EPS) return CLOCKWISE;
	if (dot(a, b) < -EPS) return ONLINE_BACK;
	if (norm(a) < norm(b)) return ONLINE_FRONT;
	return ON_SEGMENT;
}
bool intersect(Segment s1, Segment s2)
{
	Point p0 = s1.p1;
	Point p1 = s1.p2;
	Point p2 = s2.p1;
	Point p3 = s2.p2;
	return	ccw(p0, p1, p2) * ccw(p0, p1, p3) <= 0 &&
					ccw(p2, p3, p0) * ccw(p2, p3, p1) <= 0;
}

long double getDistance(Point a, Point b)
{
	return abs(a - b);
}
long double getDistanceLP(Line l, Point p)
{
	return abs(cross(l.p2 - l.p1, p - l.p1)) / abs(l.p2 - l.p1);
}
long double getDistanceSP(Segment s, Point p)
{
	if (dot(p - s.p1, s.p2 - s.p1) < 0) return abs(p - s.p1);
	if (dot(p - s.p2, s.p1 - s.p2) < 0) return abs(p - s.p2);
	return getDistanceLP(s, p);
}
long double getDistance(Segment s1, Segment s2)
{
	if (intersect(s1, s2)) return 0;
	return min({getDistanceSP(s1, s2.p1),
							getDistanceSP(s1, s2.p2),
							getDistanceSP(s2, s1.p1),
							getDistanceSP(s2, s1.p2)});
}

Point getCrossPoint(Segment s1, Segment s2)
{
	Vector base = s2.p2 - s2.p1;
	long double d1 = abs(cross(base, s1.p1 - s2.p1));
	long double d2 = abs(cross(base, s1.p2 - s2.p1));
	long double t = d1 / (d1 + d2);
	return s1.p1 + (s1.p2 - s1.p1) * t;
}

Line getPerpendicularBisector(Segment s)
{
	Point m = {(s.p2.x + s.p1.x) / 2, (s.p2.y + s.p1.y) / 2};
	Vector n = {(s.p2.y - s.p1.y), -(s.p2.x - s.p1.x)};
	Line pb = {m, m + n};
	return pb;
}
bool isSameLine(Line l1, Line l2)
{
	Vector v1 = l1.p2 - l1.p1, v2 = l2.p1 - l1.p1, v3 = l2.p2 - l1.p1;
	return is_parallel(v1, v2) && is_parallel(v1, v3);
}


istream &operator>>(istream &is, Point &p)
{
	is >> p.x >> p.y;
	return is;
}
istream &operator>>(istream &is, Segment &s)
{
	is >> s.p1 >> s.p2;
	return is;
}
