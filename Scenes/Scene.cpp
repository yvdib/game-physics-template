#include "Scene.h"
#include <imgui.h>
#include <cmath>

void Scene::onDraw(Renderer &renderer)
{
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));
}

void Scene::initializeBox(Scene::RigidBody &body, float M, const glm::vec3 &extent, const glm::vec3 &x_cm, const glm::vec3 &v_cm,
                          const glm::quat &r, const glm::vec3& L) {
body.M = M;
body.extent = extent;
body.x_cm = x_cm;
body.v_cm = v_cm;
body.r = r;
body.L = L;
}

glm::mat3 Scene::calculateIntertia(float mass, const glm::vec3 &extent) {
    glm::mat3 I_0(0.0f);
    I_0[0][0] = mass/12 * (std::pow(extent[1], 2)+ std::pow(extent[2], 2)); // M/12 * (b^2+c^2)
    I_0[1][1] = mass/12 * (std::pow(extent[0], 2)+ std::pow(extent[2], 2)); // M/12 * (a^2+c^2)
    I_0[2][2] = mass/12 * (std::pow(extent[0], 2)+ std::pow(extent[1], 2)); // M/12 * (a^2+b^2)
    return I_0;
}

glm::mat3 Scene::calculateWorldInverseInertia(const Scene::RigidBody &body) {
    glm::mat3 I_0_inv = glm::inverse(calculateIntertia(body.M, body.extent));
    glm::mat3 rot_r = body.getRot_r();
    glm::mat3 I_inv = rot_r *I_0_inv * glm::transpose(rot_r);
    return I_inv;
}

