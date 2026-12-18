#ifndef FILE_V2
#define FILE_V2


class v2 {
    public:
        float x;
        float y;

    v2 operator-(const v2 &o) const {
        return {x - o.x, y - o.y};
    }
};


#endif
