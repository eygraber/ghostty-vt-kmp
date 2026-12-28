#ifndef GVT_PNG_H
#define GVT_PNG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <ghostty/vt.h>

#define WUFFS_IMPLEMENTATION
#define WUFFS_CONFIG__STATIC_FUNCTIONS
#define WUFFS_CONFIG__MODULES
#define WUFFS_CONFIG__MODULE__BASE
#define WUFFS_CONFIG__MODULE__ADLER32
#define WUFFS_CONFIG__MODULE__CRC32
#define WUFFS_CONFIG__MODULE__DEFLATE
#define WUFFS_CONFIG__MODULE__PNG
#define WUFFS_CONFIG__MODULE__ZLIB

#include "gvt_wuffs_names.h"

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wunused-variable"
#pragma clang diagnostic ignored "-Wunused-const-variable"
#pragma clang diagnostic ignored "-Wsign-compare"
#pragma clang diagnostic ignored "-Wimplicit-fallthrough"
#include "wuffs-v0.4.c"
#pragma clang diagnostic pop

#define GVT_PNG_BYTES_PER_PIXEL 4u

static bool gvt_png_size(uint32_t width, uint32_t height, size_t* out) {
  uint64_t size = (uint64_t)width * (uint64_t)height * GVT_PNG_BYTES_PER_PIXEL;
  if (width == 0 || height == 0 || size > (uint64_t)SIZE_MAX) return false;
  *out = (size_t)size;
  return true;
}

static bool gvt_png_decode_into(
    wuffs_png__decoder* decoder,
    const GhosttyAllocator* allocator,
    const uint8_t* data,
    size_t data_len,
    GhosttySysImage* out) {
  wuffs_base__io_buffer source = wuffs_base__ptr_u8__reader((uint8_t*)data, data_len, true);
  wuffs_base__image_config config;
  memset(&config, 0, sizeof(config));
  wuffs_base__status status = wuffs_png__decoder__decode_image_config(decoder, &config, &source);
  if (!wuffs_base__status__is_ok(&status)) return false;

  uint32_t width = wuffs_base__pixel_config__width(&config.pixcfg);
  uint32_t height = wuffs_base__pixel_config__height(&config.pixcfg);
  size_t size = 0;
  if (!gvt_png_size(width, height, &size)) return false;
  wuffs_base__pixel_config__set(
      &config.pixcfg,
      WUFFS_BASE__PIXEL_FORMAT__RGBA_NONPREMUL,
      WUFFS_BASE__PIXEL_SUBSAMPLING__NONE,
      width,
      height);

  uint64_t work_len = wuffs_png__decoder__workbuf_len(decoder).max_incl;
  if (work_len > (uint64_t)SIZE_MAX) return false;
  uint8_t* pixels = ghostty_alloc(allocator, size);
  if (pixels == NULL) return false;
  uint8_t* work = work_len == 0 ? NULL : (uint8_t*)malloc((size_t)work_len);
  if (work_len > 0 && work == NULL) {
    ghostty_free(allocator, pixels, size);
    return false;
  }

  wuffs_base__pixel_buffer buffer;
  memset(&buffer, 0, sizeof(buffer));
  status = wuffs_base__pixel_buffer__set_from_slice(
      &buffer, &config.pixcfg, wuffs_base__make_slice_u8(pixels, size));
  if (wuffs_base__status__is_ok(&status)) {
    status = wuffs_png__decoder__decode_frame(
        decoder,
        &buffer,
        &source,
        WUFFS_BASE__PIXEL_BLEND__SRC,
        wuffs_base__make_slice_u8(work, (size_t)work_len),
        NULL);
  }
  free(work);
  if (!wuffs_base__status__is_ok(&status)) {
    ghostty_free(allocator, pixels, size);
    return false;
  }
  out->width = width;
  out->height = height;
  out->data = pixels;
  out->data_len = size;
  return true;
}

static bool gvt_decode_png(
    void* userdata,
    const GhosttyAllocator* allocator,
    const uint8_t* data,
    size_t data_len,
    GhosttySysImage* out) {
  (void)userdata;
  if (data == NULL || data_len == 0 || out == NULL) return false;
  size_t decoder_size = sizeof__wuffs_png__decoder();
  wuffs_png__decoder* decoder = (wuffs_png__decoder*)calloc(1, decoder_size);
  if (decoder == NULL) return false;
  wuffs_base__status status = wuffs_png__decoder__initialize(
      decoder, decoder_size, WUFFS_VERSION, WUFFS_INITIALIZE__DEFAULT_OPTIONS);
  bool decoded = wuffs_base__status__is_ok(&status) &&
                 gvt_png_decode_into(decoder, allocator, data, data_len, out);
  free(decoder);
  return decoded;
}

#endif
