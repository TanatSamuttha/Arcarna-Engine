#include "Init.hpp"

#include "ECS/System.hpp"
#include "Scene/Scene.hpp"
#include "Physics/Transform.hpp"
#include "Physics/RigidBody.hpp"
#include "Render/Renderer.hpp"
#include "Camera/Camera.hpp"

#include "Scripts/BoundChecker/HorizontalBound.hpp"
#include "Scripts/BoundChecker/VerticalBound.hpp"
#include "Scripts/AddBoxes/AddBoxes.hpp"
#include "Scripts/Walkable/Walkable.hpp"

namespace Arcarna
{
    void Init ()
    {
        unsigned int SceneId = Scene::NewScene();

        unsigned int CameraEId = Scene::World.NewEntity<Transform, Camera>();

        AddBoxes::RectangleTId = Texture2D::Create("Source/Workspace/Assets/Images/Rectangle.png");
        Texture2D::Load(AddBoxes::RectangleTId);

        Scene::AddStart(SceneId, AddBoxes::Start, "AddBoxes");
        Scene::AddUpdate(SceneId, Horizontalbound::Update, "Hori");
        Scene::AddUpdate(SceneId, Verticalbound::Update, "Verti");
        Scene::AddUpdate(SceneId, Walkable::Update, "Walk");

        Scene::SetScene(SceneId);
        Scene::MainCameraEntityId = CameraEId;
    }
}