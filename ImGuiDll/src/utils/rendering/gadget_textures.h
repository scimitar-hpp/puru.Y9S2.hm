#pragma once

struct ID3D11Device;
struct ID3D11ShaderResourceView;

namespace rendering {

	void initialize_gadget_icons(ID3D11Device* device);
	void shutdown_gadget_icons();

	ID3D11ShaderResourceView* get_gadget_icon(const char* gadget_name);
	ID3D11ShaderResourceView* get_gadget_placeholder_icon();
	ID3D11ShaderResourceView* get_rappel_icon();

}
