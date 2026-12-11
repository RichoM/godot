#include "GKDTree.h"

#include "core/object/class_db.h"

Variant GKDTree::nearest_point(const Variant &point) {
	if (size == 0) {
		return 0;
	}
	point_t pt = extract_point(point);
	point_t res = tree.nearest_point(pt);
	if (res.size() == 2) {
		return Vector2(res[0], res[1]);
	}
	if (res.size() == 3) {
		return Vector3(res[0], res[1], res[2]);
	}

	return Variant();
}

int GKDTree::nearest_point_index(const Variant &point) {
	point_t pt = extract_point(point);
	return tree.nearest_index(pt);
}

point_t GKDTree::extract_point(const Variant &p) const {
	point_t result;
	if (p.get_type() == Variant::VECTOR2) {
		Vector2 v = p;
		for (int i = 0; i < 2; i++) {
			result.push_back(v[i]);
		}
	}
	if (p.get_type() == Variant::VECTOR3) {
		Vector3 v = p;
		for (int i = 0; i < 3; i++) {
			result.push_back(v[i]);
		}
	}
	return result;
}

void GKDTree::_bind_methods() {
	ClassDB::bind_method(D_METHOD("initialize", "points"), &GKDTree::initialize);
	ClassDB::bind_method(D_METHOD("nearest_point", "point"), &GKDTree::nearest_point);
	ClassDB::bind_method(D_METHOD("nearest_point_index", "point"), &GKDTree::nearest_point_index);
	ClassDB::bind_method(D_METHOD("size"), &GKDTree::get_size);
}
