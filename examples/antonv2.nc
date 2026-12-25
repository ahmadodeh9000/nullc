# @author: Ahmad Odeh
# @date  : 25th Dec, 2026 
# @about : a simple AI using Q-Learning (my first AI ever)

import "raylib.h";


# 0 -> path, 1 -> wall, 2 -> lava, 3->finish

i32 map[6][6] := {
  {0, 0, 0, 2, 2, 2},
  {1, 0, 0, 2, 2, 2},
  {1, 0, 2, 2, 2, 2},
  {1, 0, 0, 0, 2, 2},
  {2, 2, 1, 0, 0, 1},
  {2, 2, 2, 1, 0, 3}
};

f32 q[6 * 6][4];


i32 best_move(i32 s) {
  i32 b := 0;

  for (i32 a := 1; a < 4; a++) {
    if (q[s][a] > q[s][b]) b := a;
  }

  return b;
}

i32 choose(i32 s) {
  if (IsKeyDown(KEY_B)) return best_move(s);
  if (GetRandomValue(1,100) <= 30) return GetRandomValue(0,1);
  return best_move(s);
}



i32 start_x;
i32 start_y;
Color colors[5];   

void forget() {
  for (i32 i := 0; i < 36; i++) {
    for (i32 a := 0; a < 4; a++) q[i][a] := 0.0;
  }
}


i32 shortest_path() {
  i32 dist[36];
  i32 queue[36];
  for (i32 i := 0; i < 36; i++) dist[i] := -1;
  i32 head := 0;
  i32 tail := 1;
  queue[0] := start_y * 6 + start_x;
  dist[queue[0]] := 0;

  while (head < tail) {
    i32 s := queue[head];
    head++;
    if (map[s / 6][s % 6] == 3) return dist[s];
    for (i32 a := 0; a < 4; a++) {
      i32 nx := s % 6;
      i32 ny := s / 6;
      if (a == 0) nx--;
      if (a == 1) nx++;
      if (a == 2) ny--;
      if (a == 3) ny++;
      if (nx < 0 || nx > 5 || ny < 0 || ny > 5) continue;
      if (map[ny][nx] == 1 || map[ny][nx] == 2) continue;
      i32 n := ny * 6 + nx;
      if (dist[n] >= 0) continue;
      dist[n] := dist[s] + 1;
      queue[tail] := n;
      tail++;
    }
  }
  return -1;
}


bool save_level() {
  u8 text[43];
  i32 n := 0;
  for (i32 r := 0; r < 6; r++) {
    for (i32 c := 0; c < 6; c++) {
      i32 t := map[r][c];
      if (c == start_x && r == start_y) t := 4;
      text[n] := (u8)(48 + t);  
      n++;
    }
    text[n] := (u8)10;           
    n++;
  }
  text[n] := (u8)0;
  return SaveFileText("level.txt", text);
}

bool load_level() {
  if (!FileExists("level.txt")) return false;
  u8* text := LoadFileText("level.txt");
  if (text == null) return false;
  i32 tiles[36];
  i32 n := 0;
  i32 starts := 0;
  for (i32 i := 0; text[i] != (u8)0 && n < 36; i++) {
    i32 t := (i32)text[i] - 48;
    if (t < 0 || t > 4) continue;
    tiles[n] := t;
    if (t == 4) starts++;
    n++;
  }
  UnloadFileText(text);
  if (n != 36 || starts != 1) return false;   

  for (i32 i := 0; i < 36; i++) {
    map[i / 6][i % 6] := tiles[i];
    if (tiles[i] == 4) {
      start_x := i % 6;
      start_y := i / 6;
      map[i / 6][i % 6] := 0;
    }
  }
  return true;
}

u8* tool_name(i32 t) {
  if (t == 1) return "2 wall";
  if (t == 2) return "3 lava";
  if (t == 3) return "4 finish";
  if (t == 4) return "5 start";
  return "1 path";
}


void draw_arrow(i32 c, i32 r) {
  i32 s := r * 6 + c;
  i32 b := best_move(s);
  if (q[s][b] == 0.0) return;
  f32 strength := 0.25 + q[s][b] * 0.075;
  if (strength < 0.15) strength := 0.15;
  if (strength > 1.0) strength := 1.0;
  Vector2 mid;
  mid.x := (f32)(130 + c * 90 + 45);
  mid.y := (f32)(30 + r * 90 + 45);
  f32 turn := 0.0;
  if (b == 0) turn := 180.0;
  if (b == 2) turn := 270.0;
  if (b == 3) turn := 90.0;
  DrawPoly(mid, 3, 18.0, turn, Fade(YELLOW, strength));
}

i32 main() {
  InitWindow(800,600,"NullAI");
  SetTargetFPS(60);
  
  # AI values 
  i32 x := 0;
  i32 y := 0;


  i32 frame   := 0;
  i32 wins    := 0;
  i32 deaths  := 0;

  colors[0] := WHITE;
  colors[1] := DARKGRAY;
  colors[2] := RED;
  colors[3] := GREEN;
  colors[4] := BLUE;
  i32 tool := 1;
  bool paused := false;
  bool show := true;
  u8* message := "";

  while (!WindowShouldClose()) {

    bool restart := false;
    for (i32 t := 0; t < 5; t++) {
      if (IsKeyPressed(KEY_ONE + t)) tool := t;
    }
    if (IsKeyPressed(KEY_P)) paused := !paused;
    if (IsKeyPressed(KEY_V)) show := !show;
    if (IsKeyPressed(KEY_R)) { restart := true; message := "forgot"; }
    if (IsKeyPressed(KEY_S)) {
      message := "save failed";
      if (save_level()) message := "saved";
    }
    if (IsKeyPressed(KEY_L)) {
      message := "no good save";
      if (load_level()) { restart := true; message := "loaded"; }
    }
    if (IsKeyPressed(KEY_C)) {
      for (i32 i := 0; i < 36; i++) map[i / 6][i % 6] := 0;
      map[5][5] := 3;
      start_x := 0;
      start_y := 0;
      restart := true;
      message := "cleared";
    }
    if (restart) {
      forget();
      wins := 0;
      deaths := 0;
      x := start_x;
      y := start_y;
    }

    i32 mx := GetMouseX();
    i32 my := GetMouseY();
    i32 mc := (mx - 130) / 90;
    i32 mr := (my - 30) / 90;
    bool on_grid := mx >= 130 && mx < 670 && my >= 30 && my < 570;
    bool left := IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    bool right := IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
    if (on_grid && (left || right)) {
      bool on_start := mc == start_x && mr == start_y;
      if (right) {
        map[mr][mc] := 0;
      } else if (tool == 4) {
        if (map[mr][mc] == 0 && !on_start) {
          start_x := mc;
          start_y := mr;
          x := mc;
          y := mr;
        }
      } else if (!on_start) {
        map[mr][mc] := tool;
      }
      if (map[y][x] == 1) { x := start_x; y := start_y; }
    }
    if (left && mx >= 10 && mx < 120) {
      for (i32 t := 0; t < 5; t++) {
        if (my >= 25 + t * 70 && my < 90 + t * 70) tool := t;
      }
    }


   // if (IsKeyPressed(KEY_LEFT))   nx -= 1;
   // if (IsKeyPressed(KEY_RIGHT))  nx += 1;
   // if (IsKeyPressed(KEY_UP))     ny -= 1;
   // if (IsKeyPressed(KEY_DOWN))   ny += 1;

    frame++;
    i32 move := 0;
    if (frame % 10 == 0)       move := 1;
    if (IsKeyDown(KEY_SPACE))  move := 50;
    if (paused || left || right) move := 0; 

    for (i32 m := 0; m < move; m++) {
      i32 s := y * 6 + x;
      i32 a := choose(s);

      i32 nx := x;
      i32 ny := y;

      if (a == 0) nx--;
      if (a == 1) nx++;
      if (a == 2) ny--;
      if (a == 3) ny++;

      if (nx < 0 || nx > 5 || ny < 0 || ny > 5 || map[ny][nx] == 1) {
        nx := x;
        ny := y;
      }
      

      if (nx >= 0 && nx < 6 && ny >= 0 && ny < 6) {
          y := ny;
          x := nx;
      }
      

      i32 tile := map[ny][nx];
      i32 next := ny * 6 + nx;
      f32 reward := -0.1;
      f32 future := 0.0;

      if (tile == 2) reward := -10.0;
      else if (tile == 3) reward := 10.0;
      else future := q[next][best_move(next)];
      

      q[s][a] += 0.1 * (reward + 0.95 * future - q[s][a]);


      x := nx;
      y := ny;
      if (tile == 2) {
        deaths++;
        x := 0; y := 0;
      }

      if (tile == 3) {
        wins ++;
        x := 0; y := 0;
      }
      if (tile >= 2) { x := start_x; y := start_y; }  
    }

 


    BeginDrawing();
    ClearBackground(RAYWHITE);
      for (i32 r := 0; r < 6; r++) {
        for (i32 c := 0; c < 6; c++) {
          i32 px := 130 + c * 90;
          i32 py := 30 + r * 90;

          if (map[r][c] == 1) DrawRectangle(px,py,90,90,DARKGRAY);
          if (map[r][c] == 2) DrawRectangle(px,py,90,90,RED);
          if (map[r][c] == 3) DrawRectangle(px,py,90,90,GREEN);
          if (map[r][c] == 0) DrawRectangleLines(px,py,90,90,GRAY);
          if (show && map[r][c] == 0) draw_arrow(c, r);   # NEW

        }

      } 
    
      #drawing player
      DrawCircle(130 + x * 90 + (90 / 2), 30 + y * 90 + (90 / 2) , 20,BLUE);
      DrawText(TextFormat("wins : %d  deaths: %d",wins,deaths),130,5,20,BLACK);


      DrawCircleLines(130 + start_x * 90 + 45, 30 + start_y * 90 + 45, 32.0, BLUE);
      if (on_grid) {
        DrawRectangle(130 + mc * 90, 30 + mr * 90, 90, 90, Fade(colors[tool], 0.4));
        DrawRectangleLines(130 + mc * 90, 30 + mr * 90, 90, 90, BLACK);
      }


      for (i32 t := 0; t < 5; t++) {
        i32 ty := 30 + t * 70;
        if (t == tool) DrawRectangle(10, ty - 5, 110, 65, SKYBLUE);
        DrawRectangle(20, ty, 34, 34, colors[t]);
        DrawRectangleLines(20, ty, 34, 34, GRAY);
        DrawText(tool_name(t), 20, ty + 38, 20, BLACK);
      }


      i32 path := shortest_path();
      if (path >= 0) DrawText(TextFormat("shortest\n%d moves", path), 685, 30, 20, BLACK);
      else DrawText("NO WAY\nHOME!", 685, 30, 20, RED);
      if (paused) DrawText("PAUSED", 685, 110, 20, BLUE);
      DrawText(message, 10, 400, 14, BLUE);
      DrawText("SPACE train   B best   P pause   V arrows   R forget   C clear   S save   L load", 20, 578, 16, GRAY);
    EndDrawing();
  }

  CloseWindow();

}
