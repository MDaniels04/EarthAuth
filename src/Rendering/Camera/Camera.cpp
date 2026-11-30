#include "EarthAuth/Rendering/Camera/Camera.h"

#include "EarthAuth/WindowManager/WindowManager_GLFW.h"

namespace LabRat
{
    Camera::Camera()
    : m_FOV(45.f), m_AspectRatio(4.f/3.f), m_NearClip(0.1f), m_FarClip(100.f),
      m_CameraPosition({0.f,0.f,0.f}), m_CameraRotation({0.f,0.f,0.f})
    {
        UpdateVectors();
    }

    Camera::~Camera()
    {
    }

    Camera::Camera(float FOV, float AspectRatio, float NearClip, float FarClip, glm::vec3 CameraPosition, glm::vec3 CameraRotation)
        : m_FOV(FOV), m_AspectRatio(AspectRatio), m_NearClip(NearClip), m_FarClip(FarClip),
          m_CameraPosition(CameraPosition), m_CameraRotation(CameraRotation)
    {
        UpdateVectors();
    }

    auto Camera::SetCameraRotation(glm::vec3 CameraRotation) -> void
    {
        m_CameraRotation = CameraRotation;

        m_CameraRotation.y = std::clamp(CameraRotation.y, -85.f, 85.f);

        UpdateVectors();
    }

    auto Camera::UpdateVectors() -> void
    {
        m_CameraForwardVector = glm::vec3(
         cos(glm::radians(m_CameraRotation[2])) * cos(glm::radians(m_CameraRotation[1])),
         sin(glm::radians(m_CameraRotation[1])),
         sin(glm::radians(m_CameraRotation[2])) * cos(glm::radians(m_CameraRotation[1]))
        );

        m_CameraRightVector = glm::normalize(glm::cross(m_CameraForwardVector, glm::vec3(0.f,1.f,0.f)));

        m_CameraUpVector = glm::normalize(glm::cross(m_CameraRightVector, m_CameraForwardVector));
    }
}
