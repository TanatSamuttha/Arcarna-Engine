#include "Scene/Scene.hpp"
#include "Render/Render.hpp"
#include "Camera/Camera.hpp"
#include "Input/Input.hpp"
#include "Physics/Physics.hpp"

#include "Scripts/BoundChecker/HorizontalBound.hpp"
#include "Scripts/BoundChecker/VerticalBound.hpp"
#include "Scripts/AddBoxes/AddBoxes.hpp"
#include "Scripts/Walkable/Walkable.hpp"

namespace Arcarna
{
    inline void Init ()
    {
        // Default initializations
        Render::Init();
        Mesh::Init();

        Scene::AddUniversalStart(Arcarna::Physics::Start, "Physics");
        Scene::AddUniversalUpdate(Arcarna::Physics::Update, "Physics");

        // Additional initializations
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