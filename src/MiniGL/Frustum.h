#pragma once
#include "Camera.h"

namespace mgl
{
    struct Plane
    {
        glm::vec3 normal = { 0.f, 1.f, 0.f };
        float     distance = 0.f;
        Plane() = default;

        Plane(const glm::vec3& point, const glm::vec3& n)
            : normal(glm::normalize(n))
            , distance(glm::dot(normal, point))
        {
        }

        /// <summary>
        /// used to determine the side of the point 
        /// </summary>
        /// <param name="p">point to analyse</param>
        /// <returns>return >0 or <0 </returns>
        float getSignedDistanceToPlane(const glm::vec3& point) const
        {
            return glm::dot(normal, point) - distance;
        }
    };

    struct Frustum
    {
        Plane topFace;
        Plane bottomFace;

        Plane rightFace;
        Plane leftFace;

        Plane farFace;
        Plane nearFace;

        //public Frustum createFrustumFromCamera(const Camera& cam);
    };

    /*
    Frustum createFrustumFromCamera(const Camera& cam)
    {
        Frustum     frustum_faces;
        glm::vec3 pos = cam.GetPosition();
        glm::vec3 front = cam.GetForward();
        glm::vec3 up = cam.GetUp();
        glm::vec3 right = cam.GetRight();

        float aspect = cam.GetAspect();
        float zNear = cam.GetNear();
        float zFar = cam.GetFar();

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

    struct AABB
    {
        glm::vec3 center{ 0.f, 0.f, 0.f };
        glm::vec3 extents{ 0.f, 0.f, 0.f };

        AABB(){}

        AABB(const glm::vec3& min, const glm::vec3& max)
            : center{ (max + min) * 0.5f },
            extents{ max.x - center.x, max.y - center.y, max.z - center.z }
        {
        }

        AABB(const glm::vec3& inCenter, float iI, float iJ, float iK)
            : center{ inCenter }, extents{ iI, iJ, iK }
        {
        }

        bool isOnOrForwardPlane(const Plane& plane) const
        {
            // Compute the projection interval radius of b onto L(t) = b.c + t * p.n
            const float r = extents.x * std::abs(plane.normal.x) +
                extents.y * std::abs(plane.normal.y) + extents.z * std::abs(plane.normal.z);

            return -r <= plane.getSignedDistanceToPlane(center);
        }

        bool isOnFrustum(const Frustum& f) const
        {
            return isOnOrForwardPlane(f.leftFace) && isOnOrForwardPlane(f.rightFace)
                && isOnOrForwardPlane(f.topFace) && isOnOrForwardPlane(f.bottomFace)
                && isOnOrForwardPlane(f.nearFace) && isOnOrForwardPlane(f.farFace);
        }
    };
}