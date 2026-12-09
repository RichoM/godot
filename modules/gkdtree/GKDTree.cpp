#include "GKDTree.h"

#include "core/object/class_db.h"

void GKDTree::add(int p_value) {
	count += p_value;
}

void GKDTree::reset() {
	count = 0;
}

int GKDTree::get_total() const {
	return count;
}


Variant GKDTree::nearestPoint(const Variant &point) {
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

Array GKDTree::neighborhood(const Variant &point, float rad) const {
	if (size == 0) {
		return Array();
	}
	point_t pt = extract_point(point);
	pointVec vec = tree.neighborhood_points(pt, rad);

	Array result;
	result.resize(vec.size());
	int vector_type = vec[0].size();
	if (vector_type == 2) {
		for (int i = 0; i < vec.size(); i++) {
			result[i] = Vector2(vec[i][0], vec[i][1]);
		}
	}
	if (vector_type == 3) {
		for (int i = 0; i < vec.size(); i++) {
			result[i] = Vector3(vec[i][0], vec[i][1], vec[i][2]);
		}
	}
	return result;
}

int GKDTree::nearestPointIndex(const Variant &point) {
	point_t pt = extract_point(point);
	return tree.nearest_index(pt);
}

PackedInt32Array GKDTree::neighborhoodIndices(const Variant &point, float rad) {
	return PackedInt32Array();
	/*
	if (size == 0) {
		return PackedInt32Array();
	}
	point_t pt = extract_point(point);
	indexArr vec = tree.neighborhood_indices(pt, rad);
	PackedInt32Array arr;
	arr.resize(vec.size());
	for (int i = 0; i < vec.size(); i++) {
		arr[i] = vec[i];
	}
	if (size == 0) {
		return PackedInt32Array();
	}
	return arr;
	*/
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
	ClassDB::bind_method(D_METHOD("add", "value"), &GKDTree::add);
	ClassDB::bind_method(D_METHOD("reset"), &GKDTree::reset);
	ClassDB::bind_method(D_METHOD("get_total"), &GKDTree::get_total);

	ClassDB::bind_method(D_METHOD("initialize", "points"), &GKDTree::initialize);
	ClassDB::bind_method(D_METHOD("nearest_point", "point"), &GKDTree::nearestPoint);
	ClassDB::bind_method(D_METHOD("neighborhood", "point", "rad"), &GKDTree::neighborhood);
	ClassDB::bind_method(D_METHOD("nearest_point_index", "point"), &GKDTree::nearestPointIndex);
	ClassDB::bind_method(D_METHOD("neighborhood_indices", "point", "rad"), &GKDTree::neighborhoodIndices);
	ClassDB::bind_method(D_METHOD("size"), &GKDTree::get_size);
}

GKDTree::GKDTree() {
	count = 0;
}
