"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
const puerts_1 = require("puerts");
function OnGameStart() {
    console.warn("test");
}
function Test(param, param2, p3) {
    console.warn(`${param.Get(0).Data}`);
    param.Get(0).Data = 9;
    for (let v of param2) {
        console.warn(`${v}`);
    }
    param2.Set(0, 33);
    param2.Add(22);
    (0, puerts_1.$set)(p3, 99);
}
let GameInstance = puerts_1.argv.getByName("GameInstance");
GameInstance.TestDelegate = Test;
//# sourceMappingURL=Main.js.map