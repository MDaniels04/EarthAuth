#include "EarthAuth/Rendering/Camera/Camera.h"

#include "EarthAuth/WindowManager/WindowManager_GLFW.h"

namespace LabRat
{
    Camera::Camera()
    : m_FOV(45.f), m_AspectRatio(4.f/3.f), m_NearClip(0.1f), m_FarClip(100.f),
      m_CameraPosition({0.f,0.f,0.f}), m_CameraRotation({0.f,0.f,0.f})
    {
        UpdateVectors();

        m_ViewFrustum = CreateViewFrustum();
    }

    Camera::~Camera()
    {
    }

    Camera::Camera(float FOV, float AspectRatio, float NearClip, float FarClip, glm::vec3 CameraPosition, glm::vec3 CameraRotation)
        : m_FOV(FOV), m_AspectRatio(AspectRatio), m_NearClip(NearClip), m_FarClip(FarClip),
          m_CameraPosition(CameraPosition), m_CameraRotation(CameraRotation)
    {
        UpdateVectors();

        m_ViewFrustum = CreateViewFrustum();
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


    auto Camera::CreateViewFrustum() -> FFrustum
    {
        FFrustum ViewFrustum;

        //Compute "sides" of the frustum
        const float HalfVSide = m_FarClip * std::tanf(m_FOV * 0.5f);
        const float HalfHSide = HalfVSide * m_AspectRatio;

        const glm::vec3 FarForward = m_FarClip * m_CameraForwardVector;

        //Define each of the 6 planes that make up the frustum
        ViewFrustum.NearPlane = {  m_CameraForwardVector, glm::length(m_CameraPosition + m_NearClip * m_CameraForwardVector)};

        ViewFrustum.FarPlane = { -m_CameraForwardVector, glm::length(m_CameraPosition + FarForward)};

        ViewFrustum.RightPlane = { glm::cross(FarForward - m_CameraRightVector * HalfHSide, m_CameraUpVector), glm::length(m_CameraPosition)};

        ViewFrustum.LeftPlane = {glm::cross(m_CameraUpVector, FarForward + m_CameraRightVector * HalfHSide), glm::length(m_CameraPosition)};

        ViewFrustum.TopPlane = {glm::cross(m_CameraRightVector, FarForward - m_CameraUpVector * HalfVSide), glm::length(m_CameraPosition)};

        ViewFrustum.BottomPlane = {glm::cross(FarForward + m_CameraUpVector * HalfVSide, m_CameraRightVector), glm::length(m_CameraPosition)};

        return ViewFrustum;
    }
}
