#include "Triangle_Polygon.h"

Triangle_Polygon::Triangle_Polygon()
{
	// 頂点のデータ
	polygonData_.vertices_ = {
		{  {0.0f, 0.5f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}}, // 上頂点（赤色）
		{ {0.5f, -0.5f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}}, // 右下頂点（緑色）
		{{-0.5f, -0.5f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}}  // 左下頂点（青色）
	};
	// 頂点のインデックス
	polygonData_.indices_ = { 
	     0, 1, 2
	}; 
	polygonData_.topology_ = {
		D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST
	};
}