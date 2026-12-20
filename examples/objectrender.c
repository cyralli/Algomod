/*************************************************************************\
|                                                                         |
|    HOW TO RUN IN ALGOMOD: Create a box object in Algomod and set the    |
|       update function to:                                               |
|   		(e)=>{                                                        |
|				_ppoposX = Math.toInt(pos(0) * 100);                      |
|				_ppoposY = Math.toInt(pos(1) * 100);                      |
|				_pposizX = Math.toInt(size(0) * 100);                     |
|				_pposizY = Math.toInt(size(1) * 100);                     |
|			}                                                             |
|            Then remember to define all these previously                 |
|               mentioned variables you see in there.                     |
|                                                                         |
\*************************************************************************/

#include <stdio.h>
#include "raylib.h"
#include <stdint.h>
#include <string.h>
#include <math.h>

int main(void) {
	char varName[123]; // name can only go till 122 chars, this adds NULL
	int varValue;
	char message[256];

	Rectangle objectrect = { 0 };
	Camera2D camera = { 0 };
	camera.offset = (Vector2){300, 300};
	camera.zoom = 1.0f;

	InitWindow(600, 600, "Algodoo object tracking");
	
	while (fscanf(stdin, "%122[^=]=", varName) == 1) { // reads until '='

		if (fread(&varValue, 4, 1, stdin) != 1) { // reads next 4 bytes
			fprintf(stderr, "Expected variable value, got EOF."); // if wrong, print error!
			return -1;
		}

		// i hate this, switch case is better
		// but im not making this example hard for beginners, so were going with this..
		if (!strncmp("_ppoposX", varName, 8)) {
			objectrect.x = varValue / 100.0;
		} else if (!strncmp("_ppoposY", varName, 8)) {
			objectrect.y = -(varValue / 100.0);
		} else if (!strncmp("_pposizX", varName, 8)) {
			objectrect.width = varValue / 100.0;
		} else if (!strncmp("_pposizY", varName, 8)) {
			objectrect.height = varValue / 100.0;
		}

		camera.zoom = expf(logf(camera.zoom) + ((float)GetMouseWheelMove()*0.1f));

		// render
		BeginDrawing();

			ClearBackground(WHITE);

			BeginMode2D(camera);

				DrawRectangleRec(objectrect, RED);

			EndMode2D();

			snprintf(message, 255, "pos: %.2f,%.2f / size: %.2f,%.2f / zoom: %.2f", objectrect.x, objectrect.y, objectrect.width, objectrect.height, camera.zoom);
			DrawText(message, 0, 0, 20, BLACK);

		EndDrawing();
	
	}
	// algodoo has quit, so we do the same
	CloseWindow();
	return 0;
}
