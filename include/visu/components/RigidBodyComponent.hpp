#pragma once

#include "visu/reflect/FieldVisitor.hpp"
#include "visu/reflect/Reflect.hpp"

#include "math/Vector.hpp"

struct RigidBodyComponent {
    ee::math::Vector<3, float> velocity{0.0f, 0.0f, 0.0f};
    bool isStatic = false;
    bool isAffectByGravity = true;
};

template <> struct ee::reflection::Reflect<RigidBodyComponent> {
    static constexpr const char* name = "RigidBodyComponent";

    static void visit(RigidBodyComponent& _c, ee::reflection::FieldVisitor& _v) {
        _v.visit("Velocity", _c.velocity);
        _v.visit("IsStatic", _c.isStatic);
        _v.visit("IsAffectByGravity", _c.isAffectByGravity);
    }
};