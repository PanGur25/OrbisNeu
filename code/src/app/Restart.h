#pragma once

// Starts the game anew if something could be set up only before its start: the DirectX 11 renderer has not
// recognised the editor, or the plugins which crash it were not blocked. Does not return in this case.
void RestartIfNeeded();
