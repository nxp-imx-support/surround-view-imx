/*
 * Copyright 2017, 2022 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include <string>

#include <GLES3/gl3.h>
#include <glm/glm.hpp>

class Material
{
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;
    float alpha;

public:
    Material(glm::vec3 amb, glm::vec3 diff, glm::vec3 spec, float shin, float opacity = 1.0f)
        : ambient(amb)
        , diffuse(diff)
        , specular(spec)
        , shininess(shin)
        , alpha(opacity) { };
    virtual ~Material(void) = default;

    glm::vec3 GetAmbient(void) { return ambient; }
    glm::vec3 GetDiffuse(void) { return diffuse; }
    glm::vec3 GetSpecular(void) { return specular; }
    float GetAlpha(void) { return alpha; }
    float GetShininess(void) { return shininess; }
};
