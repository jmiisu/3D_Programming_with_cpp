#include <DX3D/Game/Game.h>
#include <DX3D/Window/Window.h>

dx3d::Game::Game()
{
	m_display = std::make_unique<Window>();
}

dx3d::Game::~Game()
{
	// delete m_display; // 스마트 포인터를 사용하므로 수동으로 삭제할 필요 없음
	// 수동으로 메모리를 해제하는 경우, delete를 사용하여 객체를 삭제
}