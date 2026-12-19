#include <cmath>
#include <raylib.h>
#include <vector>
#include "rlgl.h"
#include "raymath.h"


constexpr int window_width{1500};
constexpr int window_height{900};
float dt;


bool g_switch{true};
float g;
bool b_switch{true};
float b;
bool r_switch{true};
float r;
bool rec_display{false};

Vector2 targetpos;

float mapRange(double value, double start1, double stop1, double start2, double stop2) {
    return start2 + (stop2 - start2) * ((value - start1) / (stop1 - start1));
}

class Segment{
    public:
    
    float angle;
    float length;
    float width;
    Vector2 pos;
    float adjust;
    float color_factor;


    Segment(float a, float l, float w, const Vector2& p, float ad, float cf): angle{a}, length{l}, width{w}, pos{p}, adjust{ad}, color_factor{cf} {}

    void display(const Color& color1, const Color& color2)const{
        rlPushMatrix();
            rlTranslatef(pos.x, pos.y, 0);
            rlRotatef(angle * RAD2DEG, 0, 0, 1);
            DrawLineEx({ 0.0f, 0.0f }, { length, 0.0f }, width, ColorLerp(color1, color2, color_factor));
            
        rlPopMatrix();
    }

    void update(const Vector2& target, const Vector2& end){
        float angToEnd = std::atan2(end.y - pos.y, end.x - pos.x);
        float angToTarget = std::atan2(target.y - pos.y, target.x - pos.x);
        float delta = angToTarget - angToEnd;
        while(delta < -PI){delta += (2*PI);}
        while(delta > PI){delta -= (2*PI);}
        angle += adjust * delta;
        
    }

};

class Limb{
    public:

    int numSegments;
    std::vector<Segment> segments;
    Vector2 startpos{float(window_width)/2.0f,window_height};
    Vector2 endpos;
    float total_length;
    int endcircrange_radius{100};


    float getLength(){
        float totallen{0};
        for(const auto& segment: segments){
            totallen += segment.length;
        }
        return totallen;
    }

    Limb(int N, float w, float l){
        numSegments = N;
        segments.reserve(numSegments);

        for(int i{0}; i < numSegments; i++){
            segments.push_back(Segment{0,mapRange(i, 0, l, 50, 150),
                mapRange(i, 0, w, 20, 4),startpos,mapRange(i, 0, numSegments, 1.0, 0.05),
                mapRange(i, 0, numSegments, 1, 0.3)});
        }
        total_length = getLength();
        
    }


    


    Vector2 getEndpt()const{
        int n = numSegments - 1;
        Segment last = segments[n];
        Vector2 end;
        end.x = last.pos.x + last.length * cos(last.angle);
        end.y = last.pos.y + last.length * sin(last.angle);
        return end;
    }

    void update(){
        int n = numSegments - 1;
        for(int i{n}; i >= 0; i--){
            Segment& s = segments[i];
            endpos = getEndpt();
            s.update(targetpos, endpos);

            for(int j{i+1}; j <= n; j++){
                Segment& u = segments[j];
                const Segment& p = segments[j - 1];
                u.pos.x = p.pos.x + p.length * cos(p.angle);
                u.pos.y = p.pos.y + p.length * sin(p.angle);

            }
        }
        
    }

    void display(){
        constexpr float speed = 100.0f;
        if(g_switch)g -= speed * dt;
        else{g += speed*dt;}

        if(g <= 10)g_switch = false;
        if(g >= 200)g_switch = true;

        if(b_switch)b -= speed*dt * 0.7;
        else{b += speed*dt *0.7;}

        if(b <= 10)b_switch = false;
        if(b >= 200)b_switch = true;

        if(r_switch) r -= speed * dt * 0.5;
        else{r += speed * dt * 0.5;}

        if(r <= 10)r_switch = false;
        if(r >= 200)r_switch = true;

        Color col1{static_cast<unsigned char>(r),static_cast<unsigned char>(g),120,255};
        Color col2{200,60,static_cast<unsigned char>(b),255};
        for(const auto& s : segments){
            s.display(col1,col2);
        }
    }



};


//target part
constexpr int max_target_count{100};
constexpr int motionconst{6};
float escape_factor{1};


class Target{
    public:
    Vector2 center{float(GetRandomValue(0, window_width)),float(GetRandomValue(0, window_height))};
    int radius{8};

    void display()const{
        DrawCircle(center.x, center.y, radius, WHITE);
    }

    bool checkbodycol(const Limb& limb){
        Segment last_limb_segment = limb.segments[limb.numSegments-1];
        Vector2 endpt = limb.getEndpt();

        return CheckCollisionPointCircle(endpt, center, radius);
    }

    Vector2 getBias(const Limb& limb){
        Vector2 normal_bias_vec{0.0f,0.0f};
        Vector2 escape_vector{0.0f,0.0f};

        Rectangle bias_rec{limb.startpos.x - 100, limb.startpos.y - 200, 200, 200};
        if(CheckCollisionPointRec(center, bias_rec)){
            if(center.x < limb.startpos.x){
                normal_bias_vec={-3.0f,-1.5};
            }
            else{
                normal_bias_vec={3.0f,-1.5};
            }
        }
        
        Rectangle secondary_bias_rectangle{0,0,window_width,float(window_height)/3.0f};
        Rectangle thirdbiasrec{0,0,(window_width-limb.startpos.x)/2,window_height};
        Rectangle fourthbiasrec{limb.startpos.x + thirdbiasrec.width, 0, thirdbiasrec.width,thirdbiasrec.height};

        if(CheckCollisionPointRec(center, secondary_bias_rectangle) && CheckCollisionPointRec(center, thirdbiasrec))normal_bias_vec={1.0f,1.0f};
        else if(CheckCollisionPointRec(center, secondary_bias_rectangle) && CheckCollisionPointRec(center, fourthbiasrec))normal_bias_vec={-1.0f,1.0f};
        else if(CheckCollisionPointRec(center, secondary_bias_rectangle))normal_bias_vec={0.0f,1.0f};
        else if(CheckCollisionPointRec(center, thirdbiasrec))normal_bias_vec={1.0f,0.0f};
        else if(CheckCollisionPointRec(center, fourthbiasrec))normal_bias_vec={-1.0f,0.0f};
        
        if(CheckCollisionPointCircle(center, limb.endpos, limb.endcircrange_radius)){   
            float dx = center.x - limb.endpos.x;
            float dy = center.y - limb.endpos.y;
            float dist = std::sqrt(dx * dx + dy * dy);
            float cos_a = dx/dist;
            float sin_a = dy/dist;
            escape_vector={escape_factor * cos_a,escape_factor * sin_a};
        }
        return normal_bias_vec + escape_vector;

        
    }

    void update(const Limb& limb){

        Vector2 biasvec = getBias(limb);

        center.x += GetRandomValue(-motionconst, motionconst) + biasvec.x;
        center.y += GetRandomValue(-motionconst, motionconst) + biasvec.y/2;

        center.x = std::fmod(center.x + window_width,window_width);
        center.y = std::fmod(center.y + window_height,window_height);

    }

};

std::vector<Target> targets;

void CreateTargets(){
    if(targets.size() < max_target_count){
        targets.push_back(Target{});
    }
}

int ChooseTarget(const Limb& limb){
    if (targets.empty()) return -1;

    Vector2 endpt = limb.getEndpt();
    float currentmin = INFINITY;

    int current_idx{0};

    for(int i{0}; i < targets.size(); i++){
        Target target = targets[i];
        float dx = target.center.x - endpt.x;
        float dy = target.center.y - endpt.y;
        float distsqr = (dx * dx + dy * dy);

        //distance to root
        float dx2 = target.center.x - limb.startpos.x;
        float dy2 = target.center.y - limb.startpos.y;
        float dist_to_rootsqr = (dx2 * dx2 + dy2 * dy2);

        if(dist_to_rootsqr > limb.total_length * limb.total_length)continue;

        if(distsqr < currentmin){
            currentmin = distsqr;
            current_idx = i;
        }
    }

    return current_idx;

    

}

void UpdateTargets(const Limb& limb){
    for(auto& target : targets){
        target.update(limb);
    }
}


int main(){
    InitWindow(window_width, window_height, "t");
    SetTargetFPS(60);
    Limb limb{12,10,100};
    targets.reserve(max_target_count);
    

    while(!WindowShouldClose()){
        dt = GetFrameTime();
        CreateTargets();
        UpdateTargets(limb);

        if(IsKeyPressed(KEY_D))rec_display = !rec_display;
        if(IsKeyPressed(KEY_UP))escape_factor++;
        if(IsKeyPressed(KEY_DOWN))escape_factor--;

        int current_target_idx = ChooseTarget(limb);
        if (current_target_idx >= 0 && static_cast<size_t>(current_target_idx) < targets.size()){
            Target& target = targets[current_target_idx];
            
            targetpos = target.center;
            limb.update();

            if(target.checkbodycol(limb)){
                targets.erase(targets.begin() + current_target_idx);
            }


        }

        BeginDrawing();
        ClearBackground(BLACK);
        limb.display();
        for(const auto& t : targets){
            t.display();
        }

        if(rec_display){
            DrawRectangle(limb.startpos.x - 100, limb.startpos.y - 200, 200, 200, {180,20,20,120}); //red
            Rectangle secondary_bias_rectangle{0,0,window_width,float(window_height)/3.0f}; //green
            DrawRectangleRec(secondary_bias_rectangle, {0,180,20,150});
            Rectangle thirdbiasrec{0,0,(window_width-limb.startpos.x)/2,window_height}; //yellow left
            DrawRectangleRec(thirdbiasrec, {120,120,0,180});
            Rectangle fourthbiasrec{limb.startpos.x + thirdbiasrec.width, 0, thirdbiasrec.width,thirdbiasrec.height}; //yellow right
            DrawRectangleRec(fourthbiasrec, {120,120,0,180});
            DrawCircle(limb.endpos.x, limb.endpos.y, limb.endcircrange_radius, {180,20,90,120}); //limb endcircle
        }

        DrawText(TextFormat("Escape Factor: %1.f", escape_factor), 20, 20, 20, RAYWHITE);

        EndDrawing();
    }
    CloseWindow();
    return 0;

    }
