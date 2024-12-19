#pragma once

#include "Common.h"

/** @file AssetManager.h
 *  @brief Singleton manager class for loading and caching game textures.
 */

/** @brief Singleton manager for loading game textures.  */
class AssetManager
{
public:
    /** @brief Get singleton instance of texture manager.
     *  @returns Reference to the singleton instance.
     */
    static AssetManager& getInstance();

    /** @brief Load texture from file into cache.
     *  @param path File path to texture resource.
     */
    void loadTexture(string const& path);

    /** @brief Get texture from cache, loading it if needed.
     *  @param path File path to texture resource.
     *  @returns Const reference to cached texture.
     */
    Texture const& getTexture(const std::string& path);

    /** @brief Get part of texture from cache, loading it if needed.
     *  @param path File path to texture resource.
     *  @param col The column in sprite texture.
     *  @param row The row in the sprite texture.
     *  @param width The width of the textures.
     *  @param height The height of the textures.
     *  @returns Const reference to part of cached texture.
     */
    Texture const& getTexturePos(string const& path, int row, int col, int width = TILE, int height = TILE);

    /** @brief Generate a random tile position from a set of valid coordinates.
     *  @param defaultChanse The default chance of base tile (pos 0 in vector).
     *  @param coords A vector of valid tile coordinates.
     *  @returns A random tile position as a pair of integers.
     */
    static pair<int, int> randomTilePos(int defaultChanse, vector<pair<int, int>> const& coords);

    /** @brief Load font from file into cache.
     *  @param path File path to font resource.
     */
    void loadFont(string const& path);

    /** @brief Get font from cache, loading it if needed.
     *  @param path File path to font resource.
     *  @returns Const reference to cached font.
     */
    Font const& getFont(const std::string& path);

private:
    /** @brief Private constructor for singleton pattern. */
    AssetManager() = default;

    map<string, Texture> textures;
    map<string, Font> fonts;
};
