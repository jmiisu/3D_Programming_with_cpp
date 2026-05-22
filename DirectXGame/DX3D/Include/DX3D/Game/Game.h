#pragma once
#include <DX3D/Core/Base.h>
#include <DX3D/Core/Core.h>

namespace dx3d
{
	class Game : public Base
	{
	public:
		Game();
		virtual ~Game() override;

		virtual void run() final;

	private:
		// 아래의 기본 포인터는 window 인스턴스의 주소를 가지고 delete로 "수동적으로" 메모리를 관리해야 함.
		// 하지만 이런 포인터가 여러 개 생성될 경우 관리하기가 힘들어짐 (매번 삭제하는 것을 까먹거나 어느 타이밍에 삭제할지 애매) 
		// -> 메모리 누수 문제
		
		// Window* m_display{};
		
		// 스마트 포인터의 경우 소멸자에서 자동 소멸되도록 구성 -> 메모리 누수 방지
		std::unique_ptr<Window> m_display{};
		bool m_isRunning{ true };
	};
}

