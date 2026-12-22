#include "Quad_Polygon.h"


Quad_Polygon::Quad_Polygon()
{
    polygonData_.vertices_ = {
        { { -0.5f,  0.5f, 0.0f },{ 1.0, 1.0, 1.0, 1.0 } },  // 左上
        { {  0.5f,  0.5f, 0.0f },{ 1.0, 1.0, 1.0, 1.0 } },  // 右上
        { { -0.5f, -0.5f, 0.0f },{ 1.0, 1.0, 1.0, 1.0 } },  // 左下
        { {  0.5f, -0.5f, 0.0f },{ 1.0, 1.0, 1.0, 1.0 } }   // 右下
    };
    polygonData_.indices_ = {
        0, 1, 2,
        2, 1, 3
    }; 
    polygonData_.topology_ = {
        D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP
    };
}
