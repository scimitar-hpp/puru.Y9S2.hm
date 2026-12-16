#include "texture_loader.h"

#include <d3d11.h>
#include <wincodec.h>

#include <vector>

#pragma comment(lib, "windowscodecs.lib")

namespace rendering
{

	bool load_png_texture(ID3D11Device* device, const unsigned char* data, size_t size, ID3D11ShaderResourceView** out_srv, bool key_black)
	{
		if (!device || !data || size == 0 || !out_srv)
			return false;

		*out_srv = nullptr;

		IWICImagingFactory* factory = nullptr;
		if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))))
			return false;

		IWICStream* stream = nullptr;
		if (FAILED(factory->CreateStream(&stream)))
		{
			factory->Release( );
			return false;
		}

		if (FAILED(stream->InitializeFromMemory(const_cast<BYTE*>(reinterpret_cast<const BYTE*>(data)), static_cast<DWORD>(size))))
		{
			stream->Release( );
			factory->Release( );
			return false;
		}

		IWICBitmapDecoder* decoder = nullptr;
		if (FAILED(factory->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnLoad, &decoder)))
		{
			stream->Release( );
			factory->Release( );
			return false;
		}

		IWICBitmapFrameDecode* frame = nullptr;
		if (FAILED(decoder->GetFrame(0, &frame)))
		{
			decoder->Release( );
			stream->Release( );
			factory->Release( );
			return false;
		}

		IWICFormatConverter* converter = nullptr;
		if (FAILED(factory->CreateFormatConverter(&converter)))
		{
			frame->Release( );
			decoder->Release( );
			stream->Release( );
			factory->Release( );
			return false;
		}

		if (FAILED(converter->Initialize(frame, GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0.f, WICBitmapPaletteTypeCustom)))
		{
			converter->Release( );
			frame->Release( );
			decoder->Release( );
			stream->Release( );
			factory->Release( );
			return false;
		}

		UINT width = 0;
		UINT height = 0;
		converter->GetSize(&width, &height);
		if (width == 0 || height == 0)
		{
			converter->Release( );
			frame->Release( );
			decoder->Release( );
			stream->Release( );
			factory->Release( );
			return false;
		}

		const UINT stride = width * 4;
		const UINT image_size = stride * height;
		std::vector<BYTE> pixels(image_size);

		if (FAILED(converter->CopyPixels(nullptr, stride, image_size, pixels.data( ))))
		{
			converter->Release( );
			frame->Release( );
			decoder->Release( );
			stream->Release( );
			factory->Release( );
			return false;
		}

		if (key_black)
		{
			for (UINT i = 0; i < image_size; i += 4)
			{
				const unsigned lum = (static_cast<unsigned>(pixels[i]) + pixels[i + 1] + pixels[i + 2]) / 3;
				pixels[i + 3] = static_cast<BYTE>(lum);
			}
		}

		D3D11_TEXTURE2D_DESC tex_desc{};
		tex_desc.Width = width;
		tex_desc.Height = height;
		tex_desc.MipLevels = 1;
		tex_desc.ArraySize = 1;
		tex_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		tex_desc.SampleDesc.Count = 1;
		tex_desc.Usage = D3D11_USAGE_DEFAULT;
		tex_desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

		D3D11_SUBRESOURCE_DATA subresource{};
		subresource.pSysMem = pixels.data( );
		subresource.SysMemPitch = stride;

		ID3D11Texture2D* texture = nullptr;
		if (FAILED(device->CreateTexture2D(&tex_desc, &subresource, &texture)))
		{
			converter->Release( );
			frame->Release( );
			decoder->Release( );
			stream->Release( );
			factory->Release( );
			return false;
		}

		D3D11_SHADER_RESOURCE_VIEW_DESC srv_desc{};
		srv_desc.Format = tex_desc.Format;
		srv_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		srv_desc.Texture2D.MipLevels = 1;

		const HRESULT hr = device->CreateShaderResourceView(texture, &srv_desc, out_srv);
		texture->Release( );

		converter->Release( );
		frame->Release( );
		decoder->Release( );
		stream->Release( );
		factory->Release( );

		return SUCCEEDED(hr);
	}

}
