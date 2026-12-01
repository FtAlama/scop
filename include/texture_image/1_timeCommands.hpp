#ifndef TIMECOMMANDS_HPP

#define TIMECOMMANDS_HPP


#include "vk_context.hpp"
#include <cstdint>
#include <vulkan/vulkan_core.h>
class TimeCommands {
public:
	TimeCommands();
	~TimeCommands();
	static VkCommandBuffer beginSingleTimeCommands(vk_context &ctx);
	static void endSingleTimeCommands(vk_context &, VkCommandBuffer);
};

void transitionImageLayout(VkImage, VkFormat, VkImageLayout const, VkImageLayout const, vk_context &);
void copyBufferToImage(VkBuffer, VkImage, uint32_t, uint32_t, vk_context &);


#endif
