#pragma once

struct ID3D11Device;
struct ID3D11ShaderResourceView;

namespace rendering {

	void initialize_operator_icons(ID3D11Device* device);
	void shutdown_operator_icons();

	ID3D11ShaderResourceView* get_operator_icon(const char* operator_name);
}
