#pragma once
#include "Scene.h"

class Scene2 : public Scene
{
public:
    // Sonst verdeckt simulateStep() unten simulateStep(RigidBody&, float) der Basisklasse
    using Scene::simulateStep;

    void init() override;
    void simulateStep() override;
    void onDraw(Renderer& renderer) override;
    void onGUI() override;

private:
    // Simulationsparameter
    float dt = 0.01f;
    int   stepsPerFrame = 1;
    bool  paused = false;

    // Tastatursteuerung
    float keyForce = 5.0f;
    bool  forceAtCenter = false; // true: Kraft im Schwerpunkt (nur Translation)
    glm::vec3 lastForce = glm::vec3(0.0f);
};