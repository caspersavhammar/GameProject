#pragma once

#include "Common.h"

/** @file TextureManager.h
 *  @brief Singleton manager class for loading and caching game textures.
 */

/** @brief Singleton manager for loading game textures.  */
class TextureManager
{
public:
    /** @brief Get singleton instance of texture manager.
     *  @returns Reference to the singleton instance.
     */
    static TextureManager& getInstance();

    /** @brief Load texture from file into cache.
     *  @param path File path to texture resource.
     */
    void loadTexture(string const& path);

    /** @brief Get texture from cache, loading it if needed.
     *  @param path File path to texture resource.
     *  @returns Const reference to cached texture.
     */
    Texture const& getTexture(const std::string& path);

private:
    /** @brief Private constructor for singleton pattern. */
    TextureManager() = default;

    map<string, Texture> textures;
};
