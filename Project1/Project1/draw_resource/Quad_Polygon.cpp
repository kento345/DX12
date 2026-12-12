#include "Quad_Polygon.h"


Quad_Polygon::Quad_Polygon()
{
    polygonData_.vertices_ = {
        // 左上
        { { -0.5f,  0.5f, 0.0f },{ 1, 0, 0, 1 } },

        // 右上
        { { 0.5f,  0.5f, 0.0f },{ 0, 1, 0, 1 } },

        // 左下
        { { -0.5f, -0.5f, 0.0f },{ 0, 0, 1, 1 } },

        // 右下
        { { 0.5f, -0.5f, 0.0f },{ 1, 1, 0, 1 } }
    };
    polygonData_.indices_ = {
        0, 1, 2,  // 1つ目の三角形
        2, 1, 3   // 2つ目の三角形
    };
}
