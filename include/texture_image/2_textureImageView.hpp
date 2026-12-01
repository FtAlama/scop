#include "vk_context.hpp"
#ifndef TEXTUREIMAGEVIEW_HPP
#include "setup/6_imageViews.hpp"
#include <vulkan/vulkan.h>
#define TEXTUREIMAGEVIEW_HPP


class TextureImageView {
public:
	TextureImageView(vk_context &, VkImage, VkFormat);
	~TextureImageView();

private:
	vk_context &ctx;
	ImageView imageView;
};

#endif
