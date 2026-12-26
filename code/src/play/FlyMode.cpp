// Flying with the hero through walls

namespace GOTHIC_ENGINE {

	void FlyMode::Switch(bool on)
	{
		active = on;

		ogame->aiCam->pathSearch->collisionEnabled = !on;
		player->SetCollDet(!on);
		player->SetPhysicsEnabled(!on);
		player->SetSleeping(on);

		if (on) player->human_ai->PC_Turnings(TRUE);
	}

	void FlyMode::Fly(const zVEC3& direction)
	{
		const float SPEED = 40.0f / 16.6f; // per millisecond
		const float FAST = 5.0f;           // with Shift

		zVEC3 way = direction * (SPEED * ztimer->frameTimeFloat);

		if (KeyPress(KEY_LSHIFT))
		{
			way = way * FAST;
			ogame->GetCameraAI()->ReceiveMsg(zPLAYER_BEAMED);
			ogame->GetCameraAI()->moveTracker->Update();
		}

		player->SetPositionWorld(player->GetPositionWorld() + way);
	}

	void FlyMode::Loop()
	{
		if (!active) return;

		player->human_ai->PC_Turnings(TRUE);

		const zMAT4& camera = ogame->GetCamera()->connectedVob->trafoObjToWorld;

		if (KeyPress(KEY_W) || KeyPress(KEY_UP)) Fly(camera.GetAtVector());
		if (KeyPress(KEY_S) || KeyPress(KEY_DOWN)) Fly(camera.GetAtVector() * -1.0f);
		if (KeyPress(KEY_A) || KeyPress(KEY_LEFT)) Fly(camera.GetRightVector() * -1.0f);
		if (KeyPress(KEY_D) || KeyPress(KEY_RIGHT)) Fly(camera.GetRightVector());
	}
}
