//
// Created by Bellaedris on 11/12/2025.
//

#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "VectorUtils.h"

namespace mgl
{
class Camera
{
public:
    enum CameraDirection
    {
        Forward,
        Backward,
        Left,
        Right,
        Up,
        Down
    };

private:
    glm::vec3 m_position;
    glm::vec3 m_forward;
    glm::vec3 m_up;
    glm::vec3 m_right;
    float m_fov;
    float m_aspectRatio;
    float m_znear;
    float m_zfar;
    float m_pitch {0};
    float m_yaw {0};
    float m_speed {5.f};
    float m_viewSpeed {.1f};

    glm::mat4 m_view;
    glm::mat4 m_proj;

    bool m_updateView {true};
    bool m_updateProj {true};

    static constexpr float PITCH_LIMIT = 89.f;

    void UpdateView();
    void UpdateProjection();

    void UpdateRotation();

public:
    Camera(const glm::vec3& pos, float aspectRatio, float fov, float znear, float zfar);

    const glm::mat4& Projection();
    const glm::mat4& View();

    void ProcessMouseMovement(const glm::vec2& offset);
    void UpdatePosition(glm::vec3 dir, float dt);

    
    const glm::vec3& GetPosition()  const { return m_position;  }
    const glm::vec3& GetForward()   const { return m_forward;   }
    const glm::vec3& GetUp()        const { return m_up;        }
    const glm::vec3& GetRight()     const { return m_right;     }

    const float& GetFOV()           const { return m_fov;        }
    const float& GetAspect()        const { return m_aspectRatio;}
    const float& GetNear()          const { return m_znear;      }
    const float& GetFar()           const { return m_zfar;       }

};
}