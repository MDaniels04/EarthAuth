
#ifndef EARTHAUTH_CAMERA_H
#define EARTHAUTH_CAMERA_H

#include <pch.h>

#include "glm/glm.hpp"

namespace LabRat
{
    using namespace Maths;

    /*Our camera class handles the view with which we see the scene, and things that effect this
     * it handles frustrum culling, and variables that dictate how we see the world (e.g.: FOV, Far and Near clip planes...)
     *
     */
    class Camera
    {
    public:

        /*Default const and destrs*/
        Camera();
        ~Camera();

        Camera(float FOV, float AspectRatio, float NearClip, float FarClip, glm::vec3 CameraPosition, glm::vec3 CameraRotation);
    private:

        /*TODO currently set up in a glm independent way.... is there a point?*/

        /*Field of view of this camera*/
        float m_FOV;

        /*Aspect ratio of the camera*/
        float m_AspectRatio;

        /*Near clip FOR PROJECTION MATRIX*/
        float m_NearClip;

        /*Far clip FOR PROJECTION MATRIX*/
        float m_FarClip;

        /*position of the camera in world space*/
        glm::vec3 m_CameraPosition;

        /*direction camera points in*/
        glm::vec3 m_CameraRotation;

        glm::vec3 m_CameraForwardVector;

        glm::vec3 m_CameraUpVector;

        glm::vec3 m_CameraRightVector;

        auto CreateViewFrustum() -> FFrustum;

        /*Update the cameras forward, right, and up vectors*/
        auto UpdateVectors() -> void;

        /*The view frustum - for frustum culling calculations*/
        static inline FFrustum m_ViewFrustum = FFrustum();

        /*Is the input cube within our view frustum? Used for frustum culling voxels
         *i.e.: is it on or forward of the necessary plane
         * CentrePos -> location in world coords of the cube
         * CubeSize -> whole size of one side of the cube
         */
        static auto bCubeInPlane(const FPlane& Plane, glm::vec3 CentrePos, float CubeSize) -> bool;



    public:


        /*
         * As above, for the whole view frustum
         */
        static auto bCubeInFrustum(glm::vec3 CentrePos, float CubeSize) -> bool;

        /*GETTERS AND SETTERS*/
        inline auto GetCameraRotation() const -> glm::vec3 { return m_CameraRotation;};
        //Set is a bit more complex as it also updates the cameras vectors
        auto SetCameraRotation(glm::vec3 CameraDirection) -> void;

        /*CAMERA POSITION*/
        inline auto GetCameraPosition() const -> glm::vec3 { return m_CameraPosition; };
        inline auto SetCameraPosition(glm::vec3 CameraPosition) -> void {m_CameraPosition = CameraPosition;};

        /*CAMERA FORWARD VECTOR*/
        inline auto GetCameraForwardVector() const -> glm::vec3 { return m_CameraForwardVector; };

        /*CAMERA RIGHT VECTOR*/
        inline auto GetCameraRightVector() const -> glm::vec3 { return m_CameraRightVector; };

        /*CAMERA UP VECTOR*/
        inline auto GetCameraUpVector() const -> glm::vec3 { return m_CameraUpVector; };

        /*FOV*/
        inline auto GetFOV() const -> float { return m_FOV; };

        /*Aspect Ratio*/
        inline auto GetAspectRatio() const -> float { return m_AspectRatio; };

        /*Near clip*/
        inline auto GetNearClip() const -> float { return m_NearClip; };

        /*Far clip*/
        inline auto GetFarClip() const -> float { return m_FarClip; };


    };
}

#endif //EARTHAUTH_CAMERA_H
