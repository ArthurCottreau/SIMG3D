#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include "GPU/Texture.h"

namespace mgl
{
    class TextureCache
    {
    public:
        gpu::Texture* Get(const std::string& path)
        {
            auto it = m_cache.find(path);
            if (it != m_cache.end())
                return it->second.get();

            auto tex = std::make_unique<gpu::Texture>(
                gpu::Texture::TextureTarget::Target2D, path.c_str(), true);
            auto* raw = tex.get();
            m_cache.emplace(path, std::move(tex));
            return raw;
        }

    private:
        std::unordered_map<std::string, std::unique_ptr<gpu::Texture>> m_cache;
    };
} // mgl