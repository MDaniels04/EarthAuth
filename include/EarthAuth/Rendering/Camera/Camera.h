
#ifndef EARTHAUTH_CAMERA_H
#define EARTHAUTH_CAMERA_H

#include <pch.h>



namespace LabRat
{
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

    private:

        /*Field of view of this camera*/
        float m_FOV;


        FFrustum CreateViewFrustum();
    };
}

#endif //EARTHAUTH_CAMERA_H
