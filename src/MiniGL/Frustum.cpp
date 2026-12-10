#include "Frustum.h"

namespace mgl
{
    /*
	Frustum Frustum::createFrustumFromCamera(const Camera& cam)
	{
        Frustum     frustum_faces;
        glm::vec3 pos   = cam.GetPosition();
        glm::vec3 front = cam.GetForward();
        glm::vec3 up    = cam.GetUp();
        glm::vec3 right = cam.GetRight();

        float aspect = cam.GetAspect();
        float zNear  = cam.GetNear();
        float zFar   = cam.GetFar();

        const float halfVSide = zFar * tanf(cam.GetFOV() * .5f);
        const float halfHSide = halfVSide * aspect;
        const glm::vec3 frontMultFar = zFar * front;

        frustum_faces.nearFace = { pos + zNear * front, front };
        frustum_faces.farFace = { pos + frontMultFar, -front };
        frustum_faces.rightFace = { pos,
                                glm::cross(frontMultFar - right * halfHSide, up) };
        frustum_faces.leftFace = { pos,
                                glm::cross(up,frontMultFar + right * halfHSide) };
        frustum_faces.topFace = { pos,
                                glm::cross(right, frontMultFar - up * halfVSide) };
        frustum_faces.bottomFace = { pos,
                                glm::cross(frontMultFar + up * halfVSide, right) };

        return frustum_faces;
	}
    */
}