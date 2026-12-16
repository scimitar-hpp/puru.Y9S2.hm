#pragma once

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

#include <intrin.h>

#include <Windows.h>

#include <algorithm>
#include <atomic>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <functional>
#include <iomanip>
#include <optional>
#include <print>
#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <utility>

#define WIN32_LEAN_AND_MEAN
#include <d3d11.h>
#include <Psapi.h>
#include <TlHelp32.h>

#include "ida_defs.h"

namespace utils
{
	namespace syscall
	{
		extern "C"
		{
			//	Syscall ( NtProtectVirtualMemory )
			__forceinline auto __vm_protect(void*, void*, size_t*, std::uint32_t, std::uint32_t*) -> uint32_t;

			// Page-aligned NtProtectVirtualMemory (bypasses hooked VirtualProtect).
			inline auto protect_region(std::uintptr_t address, size_t size, std::uint32_t new_protect, std::uint32_t* old_protect) -> bool
			{
				if (!size)
					size = 1;

				SYSTEM_INFO si{ };
				GetSystemInfo(&si);

				const std::uintptr_t page = si.dwPageSize;
				const std::uintptr_t page_mask = page - 1;

				std::uintptr_t base = address & ~page_mask;
				const std::uintptr_t end = (address + size + page_mask) & ~page_mask;
				size_t region = static_cast< size_t >(end - base);

				std::uintptr_t base_ptr = base;
				std::uint32_t old = 0;

				const auto status = __vm_protect(
					reinterpret_cast< void* >(static_cast< intptr_t >(-1)),
					reinterpret_cast< void* >(&base_ptr),
					&region,
					new_protect,
					&old);

				if (status != 0)
					return false;

				if (old_protect)
					*old_protect = old;

				return true;
			}

			//	Wrapper ( does the same job as VirtualProtect )
			__forceinline auto vm_protect(std::uint64_t address, size_t size, std::uint32_t protect, std::uint32_t* old_protect) -> uint32_t
			{
				std::uint32_t old = 0;
				if (!protect_region(static_cast< std::uintptr_t >(address), size, protect, &old))
					return 0;

				return old;
			}

			//__forceinline auto get_async_key_state(int vKey) -> std::uint16_t;


		}
	}
}

namespace memory
{

	inline uint64_t ImageBase = (uint64_t)GetModuleHandle(NULL);

	template <typename T>
	__forceinline bool valid_pointer(T ptr)
	{
		std::uintptr_t address = 0;

		if constexpr (std::is_pointer_v<T>)
		{
			if (ptr == nullptr)
				return false;

			address = reinterpret_cast<std::uintptr_t>(ptr);
		}
		else if constexpr (std::is_integral_v<T>)
		{
			address = static_cast<std::uintptr_t>(ptr);
			if (address == 0)
				return false;
		}
		else
		{
			return false;
		}

		__try
		{
			volatile std::uintptr_t probe =
				*reinterpret_cast<volatile std::uintptr_t*>(address);
			(void)probe;
		}
		__except (EXCEPTION_EXECUTE_HANDLER)
		{
			return false;
		}

		return true;
	}

	inline std::uintptr_t tls_index()
	{
		const auto image_base = reinterpret_cast<std::uintptr_t>(GetModuleHandleA(nullptr));
		const auto dos = reinterpret_cast<PIMAGE_DOS_HEADER>(image_base);
		const auto nt = reinterpret_cast<PIMAGE_NT_HEADERS64>(image_base + dos->e_lfanew);
		const auto& dir = nt->OptionalHeader.DataDirectory[ IMAGE_DIRECTORY_ENTRY_TLS ];
		if (!dir.VirtualAddress) return 0;
		const auto tls = reinterpret_cast<PIMAGE_TLS_DIRECTORY64>(image_base + dir.VirtualAddress);
		const auto index = *reinterpret_cast<unsigned int*>(tls->AddressOfIndex);
		const auto slots = reinterpret_cast<std::uintptr_t*>(__readgsqword(0x58));
		return slots ? slots[ index ] : 0;
	}

	static std::vector<int> PatternToIntVector(const char* Pattern)
	{
		std::vector<int> PatternVector = std::vector<int>{};

		char* Start = const_cast<char*>(Pattern);

		char* End = const_cast<char*>(Pattern) + strlen(Pattern);

		for (char* Current = Start; Current < End; ++Current)
		{
			if (*Current == '?')
			{
				++Current;
				PatternVector.push_back(-69);
			}
			else
			{
				PatternVector.push_back(strtoul(Current, &Current, 16));
			}
		}

		return PatternVector;
	}

	template<typename T>
	static T PatternScan(const char* Pattern, uint64_t Start)
	{
		const HMODULE GameModule = (HMODULE)Start;
		const IMAGE_DOS_HEADER* DOSHeader = reinterpret_cast<IMAGE_DOS_HEADER*>(GameModule);
		const IMAGE_NT_HEADERS* NtHeaders = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<long long>(GameModule) + DOSHeader->e_lfanew);
		const size_t Size = NtHeaders->OptionalHeader.SizeOfImage;

		std::vector<int> PatternVector = PatternToIntVector(Pattern);

		uint8_t* Search = reinterpret_cast<uint8_t*>(Start);

		const size_t SizeOfPattern = PatternVector.size();
		const int* PatternData = PatternVector.data();

		for (int i = 0; i < Size - SizeOfPattern; ++i)
		{
			bool FoundSignature = true;

			for (int j = 0; j < SizeOfPattern; ++j)
			{
				if (Search[ i + j ] != PatternData[ j ] && PatternData[ j ] != -69)
				{
					FoundSignature = false;
					break;
				}
			}

			if (FoundSignature)
			{
				return reinterpret_cast<T>(&Search[ i ]);
			}
		}

		return reinterpret_cast<T>(nullptr);
	}

	

}

#define valid memory::valid_pointer
#define image memory::ImageBase
#define retaddr image

inline auto unwrap_handle(uintptr_t handle) -> uintptr_t
{
	if (!valid(handle) || !valid(*(_QWORD*)handle))
		return 0;

	if (*(char*)(handle + 11) < 0)
		return *(_QWORD*)handle;

	return *(_QWORD*)handle & ((__int64)*(int*)(handle + 8) >> 31);
}

inline auto decrypt_handle(uint64_t encrypted) -> uintptr_t
{
	return unwrap_handle((retaddr >> 33) + __ROL8__(encrypted - 16, 41));
}