#ifndef CREATION_BUFFERS_HPP

#define CREATION_BUFFERS_HPP

#include "vk_context.hpp"
#include <string>
#include <vulkan/vulkan_core.h>

struct textCoord {
  int width;
  int height;
};

class Buffer {
public:
  Buffer(vk_context &);
  Buffer(Buffer &&move) noexcept
      : ctx(move.ctx), bufferInfo(move.bufferInfo), isDestroy(move.isDestroy) {
    move.buffer = VK_NULL_HANDLE;
    move.isDestroy = true;
  }
  ~Buffer();

  VkBuffer &get() { return buffer; }
  void create(VkDeviceSize const, VkBufferUsageFlags const);
  void deleteBuffer();

private:
  vk_context &ctx;
  VkBuffer buffer = VK_NULL_HANDLE;
  VkBufferCreateInfo bufferInfo{};
  bool isDestroy = false;
};

class BufferMemory {
public:
  BufferMemory(vk_context &);
  BufferMemory(BufferMemory &&move) noexcept
      : ctx(move.ctx), bufferMemory(move.bufferMemory), isDestroy(move.isDestroy) {
    move.bufferMemory = VK_NULL_HANDLE;
    move.isDestroy = true;
  }
  ~BufferMemory();
  VkDeviceMemory &get() { return bufferMemory; }
  void deleteBufferMemory();
  void create(VkBuffer const &, VkMemoryPropertyFlags const);
	void createImage(VkImage const &, VkMemoryPropertyFlags const);

private:
  vk_context &ctx;
  VkDeviceMemory bufferMemory = VK_NULL_HANDLE;
  bool isDestroy = false;
	bool isCreated = false;
};

uint32_t findMemoryType(uint32_t, const VkMemoryPropertyFlags, vk_context &ctx);

class StagingBuffer {
public:
  StagingBuffer(vk_context &);
  void create(VkDeviceSize const, VkBufferUsageFlags const,
              VkMemoryPropertyFlags const);
  void createImage(std::string const);
  const textCoord &get_coord() const { return coord; }
  void destroyStaging();
  VkBuffer &get() { return (stagingBuffer.get()); }
  VkDeviceMemory &getMemory() { return stagingBufferMemory.get(); }
  ~StagingBuffer();

private:
  vk_context &ctx;
  textCoord coord;
  BufferMemory stagingBufferMemory;
  Buffer stagingBuffer;
  bool isDestroy = false;
  bool isCreated = false;
};

class MeshBuffer {
public:
  MeshBuffer(vk_context &);
  ~MeshBuffer();
  VkBuffer &get() { return meshBuffer.get(); }

private:
  vk_context &ctx;
  BufferMemory meshBufferMemory;
  Buffer meshBuffer;
};

void copyBuffer(VkBuffer, VkBuffer, VkDeviceSize, vk_context &);

#endif
