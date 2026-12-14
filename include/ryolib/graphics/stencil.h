#pragma once

#include "basic_types.h"
#include "../math/matrix4.h"

namespace ryo {
    // Forward declarations
    struct Renderer;

    /**
     * @brief Backend-specific internal implementation struct.
     */
    struct InternalStencil;

    /**
     * @brief A mask of shapes that clips the geometry drawn with it.
     *
     * A stencil collects shapes (rectangles, rounded rectangles and ovals) and masks the
     * geometry of every draw call it is passed to down to the area they cover, refer to
     * @ref DrawCall::stencil and @ref DrawSettings::stencil.
     *
     * The shapes are recorded when they are added and rasterized right before the geometry
     * of each draw call that uses them, so they can be changed between draw calls. Their
     * matrices are used as they are, a camera can be provided to have them transformed by
     * its view and projection like the geometry's matrix.
     *
     * @note A stencil doesn't have to be cleared between draw calls, the shapes it collects
     * are used as they are, which means a shape added once masks everything drawn after it.
     */
    struct Stencil {
        InternalStencil* internal = nullptr;

        /**
         * @brief Creates an empty stencil.
         *
         * @param[in] renderer Renderer that draws the stencil's shapes.
         *
         * @pre The @p renderer must be valid (@ref Renderer::valid() == true).
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see Renderer
         * @see error_get()
         */
        Stencil(const Renderer& renderer);
        ~Stencil();

        Stencil(const Stencil&) = delete;
        Stencil& operator=(const Stencil&) = delete;

        Stencil(Stencil&&);
        Stencil& operator=(Stencil&&);

        /**
         * @brief Checks if the stencil is valid and initialized.
         *
         * @return True if the stencil is initialized, false otherwise.
         *
         * @see Stencil()
         * @see error_get()
         */
        bool valid() const;

        /**
         * @brief Removes all of the stencil's shapes.
         *
         * @pre The stencil must be valid (@ref valid() == true).
         *
         * @return True if the stencil was cleared successfully, false on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see empty()
         * @see error_get()
         */
        bool clear();

        /**
         * @brief Checks if the stencil has any shapes.
         *
         * @pre The stencil must be valid (@ref valid() == true).
         *
         * @return True if the stencil has no shapes, false if it has any, true on failure.
         *
         * @note An empty stencil isn't rasterized and doesn't clip anything.
         *
         * @see valid()
         * @see clear()
         */
        bool empty() const;

        /**
         * @brief Adds a rectangle to the stencil.
         *
         * @param[in] matrix  Transformation matrix of the rectangle.
         * @param[in] camera  Camera to transform the matrix with, or nullptr to use it as it is.
         *
         * @pre The stencil must be valid (@ref valid() == true).
         *
         * @return True if the rectangle was added successfully, false on failure.
         *
         * @note The rectangle is a unit quad scaled by the matrix, refer to @ref Matrix4.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see draw_rounded_rectangle()
         * @see draw_oval()
         * @see Camera
         * @see error_get()
         */
        bool draw_rectangle(const Matrix4& matrix, const Camera* camera = nullptr);

        /**
         * @brief Adds a rectangle with rounded corners to the stencil.
         *
         * @param[in] matrix Transformation matrix of the rectangle.
         * @param[in] radius Radius of the rounded corners, in world units.
         * @param[in] camera Camera to transform the matrix with, or nullptr to use it as it is.
         *
         * @pre The stencil must be valid (@ref valid() == true).
         * @pre @p radius has to be greater than 0.
         *
         * @return True if the rectangle was added successfully, false on failure.
         *
         * @note The rectangle is a unit quad scaled by the matrix, refer to @ref Matrix4.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see draw_rectangle()
         * @see draw_oval()
         * @see Camera
         * @see error_get()
         */
        bool draw_rounded_rectangle(const Matrix4& matrix, float radius, const Camera* camera = nullptr);

        /**
         * @brief Adds an oval to the stencil.
         *
         * @param[in] matrix Transformation matrix of the oval.
         * @param[in] camera Camera to transform the matrix with, or nullptr to use it as it is.
         *
         * @pre The stencil must be valid (@ref valid() == true).
         *
         * @return True if the oval was added successfully, false on failure.
         *
         * @note The oval is a unit quad scaled by the matrix, refer to @ref Matrix4.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see draw_rectangle()
         * @see draw_rounded_rectangle()
         * @see Camera
         * @see error_get()
         */
        bool draw_oval(const Matrix4& matrix, const Camera* camera = nullptr);
    };
}
