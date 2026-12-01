#include "MiniGL/App.h"

class AppSimple : public mgl::App
{
public:
    AppSimple(int width, int height) : App(width, height, 4, 6) {};

protected:
    void Init() override
    {
        // initialize what needs to be rendered here
        // camera
        m_camera = std::make_unique<mgl::Camera>(glm::vec3(0, 0, 0), m_window.AspectRatio(), 70.f, .01f, 1000.f);

        // simple shader
        s.AddShaderFromFile(mgl::gpu::Shader::ShaderSource(mgl::gpu::Shader::Vertex, "shaders/default.vert"));
        s.AddShaderFromFile(mgl::gpu::Shader::ShaderSource(mgl::gpu::Shader::Fragment, "shaders/default.frag"));
        s.Create();

        // meshes to draw
        m_meshes.push_back(std::move(mgl::Mesh("resources/models/exterior.obj")));
        //m_meshes.push_back(std::move(mgl::Mesh("resources/models/backpack.obj"))); // C'est un arbre

        for (const auto& shape : m_meshes.back().shape_data)
        {
            std::cout << shape.name << " | " << shape.texture_data.id << " : " << shape.texture_data.tex.name << std::endl;
            const auto& mat = shape.texture_data;
            if (mat.id >= 0 && !mat.tex.diffuse_texname.empty())
                textures.emplace(mat.id, m_textureCache.Get("resources/models/" + mat.tex.diffuse_texname));
        }
        
        mgl::gpu::GLUtils::ClearColor({.2f, .2f, .2f, 1.f});
        mgl::gpu::GLUtils::SetDepthTesting(true);
        mgl::gpu::GLUtils::SetViewportSize(m_window.Width(), m_window.Height());
    }

    void Render() override
    {
        m_gpuDeltaTime.Begin();
        // clear the framebuffer
        mgl::gpu::GLUtils::Clear();

        // Render the frame
        mgl::gpu::GLUtils::Clear();

        s.Bind();
        s.UniformData("viewMatrix", m_camera->View());
        s.UniformData("projectionMatrix", m_camera->Projection());
        for(const auto& mesh : m_meshes)
            mesh.Draw(textures);

        m_gpuDeltaTime.End();
    }

private:
    mgl::gpu::Shader s;
    std::unique_ptr<mgl::gpu::Texture> t;
};


