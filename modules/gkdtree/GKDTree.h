#pragma once

#include "core/object/ref_counted.h"
#include "core/variant/variant.h"
#include "core/variant/typed_array.h"

#include "KDTree.h"

class GKDTree : public RefCounted {
	GDCLASS(GKDTree, RefCounted);
	
	mutable KDTree tree;
	point_t extract_point(const Variant &p) const;
	int size = 0;

protected:
	static void _bind_methods();

public:
	void initialize(Array points) {
		if (points.size() == 0) {
			return;
		}
		pointVec point_vec;
		for (int i = 0; i < points.size(); i++) {
			Variant point = points[i];
			point_vec.push_back(extract_point(point));
		}
		tree = KDTree(point_vec);
		size = points.size();
	}

	Variant nearest_point(const Variant &point);
	int nearest_point_index(const Variant &point);
	int get_size() { return size; }
};
