// @Author : GoryK
#include <bits/stdc++.h>
using namespace std;

#define int int64_t

#ifdef LOCAL
  #include "__DEBUG_TOOL.h"
#else 
  #define dbug(...)
#endif

// REGISTER_REFLECT()

using ld = long double;
const ld PI = acos(-1.0L);
const ld EPS = 1e-9;

int sgn(ld x) { return (x > EPS) - (x < -EPS); }

// ==================== 点 / 向量 ====================
struct Pt {
  ld x, y;
  Pt() : x(0), y(0) {}
  Pt(ld _x, ld _y) : x(_x), y(_y) {}

  Pt operator+(Pt b) const { return {x + b.x, y + b.y}; }
  Pt operator-(Pt b) const { return {x - b.x, y - b.y}; }
  Pt operator*(ld k) const { return {x * k, y * k}; }
  Pt operator/(ld k) const { return {x / k, y / k}; }
  bool operator==(Pt b) const { return sgn(x - b.x) == 0 && sgn(y - b.y) == 0; }
  bool operator<(Pt b) const {
    return sgn(x - b.x) == 0 ? sgn(y - b.y) < 0 : sgn(x - b.x) < 0;
  }

  ld dot(Pt b) const { return x * b.x + y * b.y; }    // 点积
  ld cross(Pt b) const { return x * b.y - y * b.x; }  // 叉积（二维外积模长）
  Pt perp() const { return {-y, x}; }                 // 逆时针旋转 90°
  Pt perp2() const { return {y, -x}; }                // 顺时针旋转 90°

  ld len() const { return hypot(x, y); }     // 模长
  ld len2() const { return x * x + y * y; }  // 模长平方
  ld angle() const { return atan2(y, x); }   // 极角 (-PI, PI]

  Pt norm() const {  // 单位向量
    ld l = len();
    return {x / l, y / l};
  }
  Pt rotate(ld t) const {  // 逆时针旋转 t 弧度
    ld c = cos(t), s = sin(t);
    return {x * c - y * s, x * s + y * c};
  }
  Pt rotate(Pt o, ld t) const {
    return o + (*this - o).rotate(t);
  }  // 绕 o 旋转
};

// 叉积（标量）：OA × OB，O 为原点
ld cross(Pt a, Pt b) { return a.cross(b); }
ld cross(Pt a, Pt b, Pt c) { return (b - a).cross(c - a); }

// 点积（标量）
ld dot(Pt a, Pt b) { return a.dot(b); }
ld dot(Pt a, Pt b, Pt c) { return (b - a).dot(c - a); }

// 距离
ld dist(Pt a, Pt b) { return (a - b).len(); }
ld dist2(Pt a, Pt b) { return (a - b).len2(); }

// 向量 a 在 b 上的投影长度（带符号）
ld proj_len(Pt a, Pt b) { return a.dot(b) / b.len(); }

// 极角排序比较器
bool angle_cmp(Pt a, Pt b) {
  if (sgn(a.cross(b)) == 0) return a.len2() < b.len2();
  return sgn(a.cross(b)) > 0;
}
// 用法: sort(p.begin(), p.end(), angle_cmp);  按逆时针排序

// ==================== 直线 / 线段 ====================
struct Line {
  Pt a, b;  // a -> b
  Line() {}
  Line(Pt _a, Pt _b) : a(_a), b(_b) {}
  Pt dir() const { return b - a; }          // 方向向量
  ld length() const { return dist(a, b); }  // 线段长度
};

// 点到直线的垂足
Pt project_to_line(Pt a, Pt b, Pt c) {
  Pt ab = b - a;
  return a + ab * ab.dot(c - a) / ab.len2();
}

// 点关于直线的对称点
Pt reflect(Pt a, Pt b, Pt c) { return project_to_line(a, b, c) * 2 - c; }

// 点到直线距离
ld dist_to_line(Pt a, Pt b, Pt c) { return abs(cross(a, b, c)) / dist(a, b); }

// 点到线段距离
ld dist_to_segment(Pt a, Pt b, Pt c) {
  if (sgn(dot(a, b, c)) <= 0) return dist(a, c);  // c 在 a 左侧
  if (sgn(dot(b, a, c)) <= 0) return dist(b, c);  // c 在 b 右侧
  return dist_to_line(a, b, c);                   // 垂足在线段上
}

// 点到线段的最近点
Pt closest_on_segment(Pt a, Pt b, Pt c) {
  Pt ab = b - a;
  ld t = clamp(dot(c - a, ab) / ab.len2(), 0.0L, 1.0L);
  return a + ab * t;
}

// 点是否在线段上
bool on_segment(Pt a, Pt b, Pt c) {
  return sgn(cross(a, b, c)) == 0 && sgn(dot(a, b, c)) >= 0 &&
         sgn(dot(b, a, c)) >= 0;
}

// 两直线交点（假设不平行/不重合）
Pt line_intersection(Pt a, Pt b, Pt c, Pt d) {
  Pt u = a - c, v = b - a, w = d - c;
  ld t = w.cross(u) / v.cross(w);
  return a + v * t;
}

// 两直线交点（表示成 a + t*(b-a), c + s*(d-c)）
pair<ld, ld> line_intersection_params(Pt a, Pt b, Pt c, Pt d) {
  Pt u = a - c, v = b - a, w = d - c;
  ld den = v.cross(w);
  ld t = w.cross(u) / den;
  ld s = v.cross(u) / den;
  return {t, s};
}

// 两线段是否相交（严格: 端点算相交）
bool segments_intersect(Pt a, Pt b, Pt c, Pt d) {
  if (on_segment(c, d, a) || on_segment(c, d, b) || on_segment(a, b, c) ||
      on_segment(a, b, d))
    return true;
  return sgn(cross(a, b, c)) * sgn(cross(a, b, d)) < 0 &&
         sgn(cross(c, d, a)) * sgn(cross(c, d, b)) < 0;
}

// 两直线是否平行
bool lines_parallel(Pt a, Pt b, Pt c, Pt d) {
  return sgn((b - a).cross(d - c)) == 0;
}

// 两直线是否重合
bool lines_collinear(Pt a, Pt b, Pt c, Pt d) {
  return sgn(cross(a, b, c)) == 0 && sgn(cross(a, b, d)) == 0;
}

// ==================== 圆 ====================
struct Circle {
  Pt o;
  ld r;
  Circle() : o(0, 0), r(0) {}
  Circle(Pt _o, ld _r) : o(_o), r(_r) {}
};

// 三点的外接圆
Circle circumcircle(Pt a, Pt b, Pt c) {
  Pt u = b - a, v = c - a;
  ld D = u.cross(v) * 2;
  if (sgn(D) == 0) return Circle(a, 0);  // 共线
  Pt center;
  center.x = a.x + (u.dot(u) * v.y - v.dot(v) * u.y) / D;
  center.y = a.y + (v.dot(v) * u.x - u.dot(u) * v.x) / D;
  return Circle(center, dist(center, a));
}

// 点与圆的位置关系: 0=外部, 1=内部, 2=边界上
int point_circle_relation(Pt p, Circle c) {
  ld d2 = dist2(p, c.o);
  if (sgn(d2 - c.r * c.r) == 0) return 2;
  return sgn(d2 - c.r * c.r) < 0 ? 1 : 0;
}

// 直线与圆的交点（返回两个交点的 pair）
int line_circle_intersection(Line L, Circle C, Pt& p1, Pt& p2) {
  Pt pr = project_to_line(L.a, L.b, C.o);
  ld d = dist(pr, C.o);
  if (sgn(d - C.r) > 0) return 0;  // 无交点
  if (sgn(d - C.r) == 0) {
    p1 = pr;
    return 1;
  }  // 相切
  ld h = sqrt(max(0.0L, C.r * C.r - d * d));
  Pt dir = L.dir().norm() * h;
  p1 = pr - dir;
  p2 = pr + dir;
  return 2;
}

// 两圆的交点
int circle_intersection(Circle c1, Circle c2, Pt& p1, Pt& p2) {
  ld d = dist(c1.o, c2.o);
  if (sgn(d) == 0) {                       // 同心
    if (sgn(c1.r - c2.r) == 0) return -1;  // 重合
    return 0;
  }
  if (sgn(d - c1.r - c2.r) > 0 || sgn(d - abs(c1.r - c2.r)) < 0) return 0;
  ld a = (c1.r * c1.r - c2.r * c2.r + d * d) / (2 * d);
  ld h = sqrt(max(0.0L, c1.r * c1.r - a * a));
  Pt mid = c1.o + (c2.o - c1.o).norm() * a;
  Pt perp = (c2.o - c1.o).perp().norm() * h;
  p1 = mid - perp;
  p2 = mid + perp;
  return sgn(h) == 0 ? 1 : 2;
}

// 点到圆的切线
int tangent_from_point(Pt p, Circle c, Pt& t1, Pt& t2) {
  ld d2 = dist2(p, c.o);
  if (sgn(d2 - c.r * c.r) < 0) return 0;  // p 在圆内
  if (sgn(d2 - c.r * c.r) == 0) {         // p 在圆上
    t1 = p;
    return 1;
  }
  ld d = sqrt(d2);
  ld base_ang = atan2(c.o.y - p.y, c.o.x - p.x);
  ld ang = acos(c.r / d);
  t1 = Pt(p.x + c.r * cos(base_ang + ang), p.y + c.r * sin(base_ang + ang));
  t2 = Pt(p.x + c.r * cos(base_ang - ang), p.y + c.r * sin(base_ang - ang));
  return 2;
}

// 两圆公切线（外公切线 + 内公切线）—— 返回切点对的 pair
int common_tangents(Circle c1, Circle c2, vector<pair<Pt, Pt>>& res) {
  res.clear();
  if (c1.r < c2.r) swap(c1, c2);
  ld d = dist(c1.o, c2.o);
  if (sgn(d) == 0 && sgn(c1.r - c2.r) == 0) return -1;  // 重合
  ld ang = atan2(c1.o.y - c2.o.y, c1.o.x - c2.o.x);
  // 外公切线
  if (sgn(d - abs(c1.r - c2.r)) >= 0) {
    ld a = acos((c1.r - c2.r) / d);
    res.emplace_back(
        Pt(c1.o.x + c1.r * cos(ang + a), c1.o.y + c1.r * sin(ang + a)),
        Pt(c2.o.x + c2.r * cos(ang + a), c2.o.y + c2.r * sin(ang + a)));
    res.emplace_back(
        Pt(c1.o.x + c1.r * cos(ang - a), c1.o.y + c1.r * sin(ang - a)),
        Pt(c2.o.x + c2.r * cos(ang - a), c2.o.y + c2.r * sin(ang - a)));
  }
  // 内公切线
  if (sgn(d - c1.r - c2.r) >= 0) {
    ld a = acos((c1.r + c2.r) / d);
    res.emplace_back(
        Pt(c1.o.x + c1.r * cos(ang + a), c1.o.y + c1.r * sin(ang + a)),
        Pt(c2.o.x - c2.r * cos(ang + a), c2.o.y - c2.r * sin(ang + a)));
    res.emplace_back(
        Pt(c1.o.x + c1.r * cos(ang - a), c1.o.y + c1.r * sin(ang - a)),
        Pt(c2.o.x - c2.r * cos(ang - a), c2.o.y - c2.r * sin(ang - a)));
  }
  return res.size();
}

// 两圆相交面积
ld circle_intersection_area(Circle c1, Circle c2) {
  ld d = dist(c1.o, c2.o);
  if (sgn(d - c1.r - c2.r) >= 0) return 0;
  if (sgn(c1.r - c2.r - d) >= 0 || sgn(c2.r - c1.r - d) >= 0)  // 包含
    return PI * min(c1.r, c2.r) * min(c1.r, c2.r);
  ld a1 = acos((c1.r * c1.r + d * d - c2.r * c2.r) / (2 * c1.r * d));
  ld a2 = acos((c2.r * c2.r + d * d - c1.r * c1.r) / (2 * c2.r * d));
  return c1.r * c1.r * (a1 - sin(2 * a1) / 2) +
         c2.r * c2.r * (a2 - sin(2 * a2) / 2);
}

// ==================== 多边形 ====================
using Polygon = vector<Pt>;

// 多边形面积（带符号：逆时针正，顺时针负）
ld polygon_area(const Polygon& poly) {
  ld area = 0;
  int n = sz(poly);
  for (int i = 0; i < n; i++) area += poly[i].cross(poly[(i + 1) % n]);
  return area / 2;
}

// 多边形周长
ld polygon_perimeter(const Polygon& poly) {
  ld p = 0;
  int n = sz(poly);
  for (int i = 0; i < n; i++) p += dist(poly[i], poly[(i + 1) % n]);
  return p;
}

// 多边形重心
Pt polygon_centroid(const Polygon& poly) {
  Pt c(0, 0);
  ld area = 0, total = 0;
  int n = sz(poly);
  for (int i = 0; i < n; i++) {
    area = poly[i].cross(poly[(i + 1) % n]);
    c.x += (poly[i].x + poly[(i + 1) % n].x) * area;
    c.y += (poly[i].y + poly[(i + 1) % n].y) * area;
    total += area;
  }
  total /= 2;
  return {c.x / (6 * total), c.y / (6 * total)};
}

// 点与多边形位置关系: 1=内部, 0=边上, -1=外部 (winding number)
int point_in_polygon(const Polygon& poly, Pt p) {
  int n = sz(poly), wn = 0;
  for (int i = 0; i < n; i++) {
    if (on_segment(poly[i], poly[(i + 1) % n], p)) return 0;
    if (poly[i].y <= p.y) {
      if (poly[(i + 1) % n].y > p.y &&
          sgn(cross(poly[i], poly[(i + 1) % n], p)) > 0)
        wn++;
    } else {
      if (poly[(i + 1) % n].y <= p.y &&
          sgn(cross(poly[i], poly[(i + 1) % n], p)) < 0)
        wn--;
    }
  }
  return wn ? 1 : -1;
}

// 判断多边形顶点顺序是否逆时针
bool is_ccw(const Polygon& poly) { return sgn(polygon_area(poly)) > 0; }

// 凸包 (Andrew's monotone chain)
Polygon convex_hull(vector<Pt> pts) {
  if (sz(pts) <= 1) return pts;
  sort(pts.begin(), pts.end());
  Polygon hull;
  for (int t = 0; t < 2; t++) {
    int base = sz(hull);
    for (Pt p : pts) {
      while (sz(hull) - base >= 2 &&
             sgn((hull.back() - hull[sz(hull) - 2]).cross(p - hull.back())) <=
                 0)
        hull.pop_back();
      hull.push_back(p);
    }
    hull.pop_back();
    reverse(pts.begin(), pts.end());
  }
  return hull;
}

// 旋转卡壳：凸多边形直径（最远点对距离）
ld rotating_calipers(const Polygon& hull) {
  int n = sz(hull);
  if (n <= 2) return dist(hull[0], hull[n - 1]);
  ld ans = 0;
  for (int i = 0, j = 1; i < n; i++) {
    while (sgn(abs(cross(hull[(i + 1) % n], hull[(j + 1) % n], hull[i]))) >
           sgn(abs(cross(hull[(i + 1) % n], hull[j], hull[i])))) {
      j = (j + 1) % n;
    }
    ans = max(ans, dist(hull[i], hull[j]));
  }
  return ans;
}

// 凸多边形最短距离（两凸包之间）
ld convex_polygon_distance(const Polygon& p, const Polygon& q) {
  // 省略实现，需要旋转卡壳的两个多边形版本
  return 0;
}

// ==================== 半平面交 ====================
// 直线 ax+by+c≥0 的半平面，法向量指向内侧
struct HalfPlane {
  Pt a, b;  // 有向直线 a -> b，左半平面
  HalfPlane() {}
  HalfPlane(Pt _a, Pt _b) : a(_a), b(_b) {}
  Pt dir() const { return b - a; }
  bool contains(Pt p) const {
    return sgn(cross(a, b, p)) <= 0;
  }  // ≤0 是左半平面
};

Pt hpi_intersection(HalfPlane u, HalfPlane v) {
  return line_intersection(u.a, u.b, v.a, v.b);
}

bool hpi_cmp(HalfPlane u, HalfPlane v) {
  ld a1 = u.dir().angle(), a2 = v.dir().angle();
  if (sgn(a1 - a2) == 0) return sgn(cross(u.a, u.b, v.b)) < 0;
  return a1 < a2;
}

vector<Pt> half_plane_intersection(vector<HalfPlane> hps) {
  sort(hps.begin(), hps.end(), hpi_cmp);
  deque<HalfPlane> dq;
  deque<Pt> pts;
  for (auto hp : hps) {
    if (!dq.empty() && sgn(dq.back().dir().angle() - hp.dir().angle()) == 0)
      continue;
    while (sz(pts) >= 2 && !hp.contains(pts.back())) {
      dq.pop_back();
      pts.pop_back();
    }
    while (sz(pts) >= 2 && !hp.contains(pts.front())) {
      dq.pop_front();
      pts.pop_front();
    }
    if (!dq.empty()) pts.push_back(hpi_intersection(dq.back(), hp));
    dq.push_back(hp);
  }
  while (sz(pts) >= 2 && !dq.front().contains(pts.back())) {
    dq.pop_back();
    pts.pop_back();
  }
  while (sz(pts) >= 2 && !dq.back().contains(pts.front())) {
    dq.pop_front();
    pts.pop_front();
  }
  pts.push_back(hpi_intersection(dq.back(), dq.front()));
  return vector<Pt>(pts.begin(), pts.end());
}

// ==================== 闵可夫斯基和 ====================
Polygon minkowski_sum(const Polygon& a, const Polygon& b) {
  int n = sz(a), m = sz(b), i = 0, j = 0;
  // 找到起始点（最低最左）
  Pt s = a[0] + b[0];
  Polygon res = {s};
  while (i < n || j < m) {
    if (j == m ||
        (i < n &&
         sgn((a[(i + 1) % n] - a[i]).cross(b[(j + 1) % m] - b[j])) >= 0))
      s = s + a[(i + 1) % n] - a[i], i++;
    else
      s = s + b[(j + 1) % m] - b[j], j++;
    if (i == n && j == m) break;
    res.push_back(s);
  }
  return res;
}

// ==================== 极角排序 / 最近点对 ====================
// 二维最近点对（分治 O(n log n)）
pair<Pt, Pt> closest_pair(vector<Pt> pts) {
  sort(pts.begin(), pts.end());
  set<Pt, decltype([](Pt a, Pt b) { return sgn(a.y - b.y) < 0; })> cand;
  ld best = 1e18;
  pair<Pt, Pt> ans;
  for (int i = 0, l = 0; i < sz(pts); i++) {
    while (sgn(pts[i].x - pts[l].x - best) > 0) cand.erase(pts[l++]);
    auto lo = cand.lower_bound(Pt(pts[i].x, pts[i].y - best));
    auto hi = cand.upper_bound(Pt(pts[i].x, pts[i].y + best));
    for (auto it = lo; it != hi; ++it) {
      ld d = dist(pts[i], *it);
      if (sgn(d - best) < 0) {
        best = d;
        ans = {pts[i], *it};
      }
    }
    cand.insert(pts[i]);
  }
  return ans;
}

// ==================== 实用工具 ====================
// 三点共线
bool collinear(Pt a, Pt b, Pt c) { return sgn(cross(a, b, c)) == 0; }

// 三角形面积
ld triangle_area(Pt a, Pt b, Pt c) { return abs(cross(a, b, c)) / 2; }

// 向量 a 在 b 的左侧/右侧
bool left_of(Pt a, Pt b, Pt p) { return sgn(cross(a, b, p)) > 0; }
bool right_of(Pt a, Pt b, Pt p) { return sgn(cross(a, b, p)) < 0; }

// 向量夹角（0 到 PI）
ld angle_between(Pt a, Pt b) {
  return acos(max(-1.0L, min(1.0L, a.dot(b) / (a.len() * b.len()))));
}

// 三角形重心 / 内心 / 垂心 / 外心
Pt centroid(Pt a, Pt b, Pt c) { return (a + b + c) / 3; }
Pt incenter(Pt a, Pt b, Pt c) {
  ld la = dist(b, c), lb = dist(c, a), lc = dist(a, b);
  return (a * la + b * lb + c * lc) / (la + lb + lc);
}
Pt orthocenter(Pt a, Pt b, Pt c) {
  return a + b + c - circumcircle(a, b, c).o * 2;
}

// 曼哈顿距离 → 切比雪夫变换
//  曼哈顿: |x1-x2| + |y1-y2|  ->  令 (x', y') = (x+y, x-y)
//  切比雪夫: max(|x1-x2|, |y1-y2|)  ->  (x', y') = (x, y)
Pt manhattan_to_chebyshev(Pt p) { return {p.x + p.y, p.x - p.y}; }
Pt chebyshev_to_manhattan(Pt p) { return {(p.x + p.y) / 2, (p.x - p.y) / 2}; }
void solve() {  
  
} 
    
int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  
  int tt = 1, _ = 0;
  std::cin >> tt;
  while (tt-- and ++_)
    // std::cout << "TEST CASE : " << _ << endl,
    solve();

  return 0;
} 
