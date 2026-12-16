#pragma once

#include "memory.h"
#include "ida_defs.h"


class ClassDescriptor
{
public:

	template<typename klass>
	static auto get(klass instance) -> ClassDescriptor*
	{
		if (!valid(instance)) return nullptr;

		auto vtable = *( _QWORD* )instance;
		if (!valid(reinterpret_cast< void* >(vtable)) || !valid(reinterpret_cast< void* >(vtable + 0x40))) return nullptr;

		auto result = *( ClassDescriptor** )(vtable + 0x38LL);
		if (!valid(result)) return nullptr;

		return result;
	}

	auto getClassID() -> _DWORD
	{
		if (!valid(this)) return 0x0;

		auto v13 = ( unsigned __int8* )this;
		if (!valid(v13) || !valid(v13 + 0x28)) return 0x0;

		return v13[28] ^ 0x14 | ((v13[31] ^ 0x82) << 24) | ((v13[30] ^ 0xF) << 16) | ((v13[29] ^ 0xB8) << 8);
	}

	

	auto getClassName() -> const char*;
};
