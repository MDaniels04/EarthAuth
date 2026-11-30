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

        //Every time we do this, we need to create a Frustum?

        //m_ViewFrustum = CreateViewFrustum();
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

        ViewFrustum.TopPlane = {glm::cross(m_CameraRightVector, FarForward - m_CameraUpVector * HalfVSide), glm::length(m_CameraPosition)};

        ViewFrustum.BottomPlane = {glm::cross(FarForward + m_CameraUpVector * HalfVSide, m_CameraRightVector), glm::length(m_CameraPosition)};

        ViewFrustum.RightPlane = { glm::cross(FarForward - m_CameraRightVector * HalfHSide, m_CameraUpVector), glm::length(m_CameraPosition)};

        ViewFrustum.LeftPlane = {glm::cross(m_CameraUpVector, FarForward + m_CameraRightVector * HalfHSide), glm::length(m_CameraPosition)};

        return ViewFrustum;
    }

    auto Camera::bCubeInFrustum(glm::vec3 CentrePos, float CubeSize) -> bool
    {
        //As this is a cube that will be grid aligned - i.e.: a voxel
        //NO consideration needs to be given to rotation.
        //Scale will be handled by the "cube size" parameter

        return (bCubeInPlane(m_ViewFrustum.NearPlane, CentrePos, CubeSize)   &&
                bCubeInPlane(m_ViewFrustum.FarPlane, CentrePos, CubeSize)    &&
                bCubeInPlane(m_ViewFrustum.TopPlane, CentrePos, CubeSize)    &&
                bCubeInPlane(m_ViewFrustum.BottomPlane, CentrePos, CubeSize) &&
                bCubeInPlane(m_ViewFrustum.RightPlane, CentrePos, CubeSize)  &&
                bCubeInPlane(m_ViewFrustum.LeftPlane, CentrePos, CubeSize));

    }

    //As discussed here: https://learnopengl.com/Guest-Articles/2021/Scene/Frustum-Culling
    //Though its always a cube, so no need for extents, and also no rotation logic in earlier steps.
    auto Camera::bCubeInPlane(const FPlane& Plane, glm::vec3 CentrePos, float CubeSize) -> bool
    {
        const float r = (std::abs(Plane.m_Normal.x) + std::abs(Plane.m_Normal.y) + std::abs(Plane.m_Normal.z)) * CubeSize;

        return -r <= Plane.GetDistanceToPlane(CentrePos);
    }
}
