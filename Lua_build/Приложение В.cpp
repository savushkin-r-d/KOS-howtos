extern "C" {
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>
}
#include <stdio.h>

int main() {
    fprintf(stderr, "Запуск Lua...\n");
    fflush(stderr);
    
    lua_State *L = luaL_newstate();
    if (!L) {
        fprintf(stderr, "Ошибка: не удалось создать Lua\n");
        fflush(stderr);
        return 1;
    }
    
    luaL_openlibs(L);
    
    if (luaL_dostring(L, "print('luaaaaa')") != 0) {
        fprintf(stderr, "Ошибка Lua: %s\n", lua_tostring(L, -1));
        fflush(stderr);
        lua_pop(L, 1);
        lua_close(L);
        return 1;
    }
    
    fprintf(stderr, "lua выполнен успешно\n");
    fflush(stderr);
    lua_close(L);
    return 0;
}