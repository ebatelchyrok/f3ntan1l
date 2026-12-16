// SAM-185: сложение двух точек запрещено (точка минус точка даёт вектор,
// точка плюс вектор даёт точку, а у суммы точек смысла нет).
// EXPECT: [SAM185-E01]
#include "fn/geom.hpp"

void Sam185E41PointPlusPoint() { (void)(fn::Point3{} + fn::Point3{}); }
