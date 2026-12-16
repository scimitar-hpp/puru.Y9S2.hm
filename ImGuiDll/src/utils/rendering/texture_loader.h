#pragma once

#include <cstddef>

struct ID3D11Device;
struct ID3D11ShaderResourceView;

namespace rendering {

	bool load_png_texture(ID3D11Device* device, const unsigned char* data, size_t size, ID3D11ShaderResourceView** out_srv, bool key_black = false);

}
