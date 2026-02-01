import { TestStruct } from "cpp";
import { $Ref, $set, argv } from "puerts";
import { MyGameInstance, TArray } from "ue";


function OnGameStart(): void {
    console.warn("test");
}

function Test(param: TArray<TestStruct>, param2: TArray<number>, p3: $Ref<number>): void {
    console.warn(`${param.Get(0).Data}`);
    param.Get(0).Data = 9;
    for (let v of param2) {
        console.warn(`${v}`);
    }
    param2.Set(0, 33);
    param2.Add(22);
    $set(p3, 99);
}


let GameInstance = argv.getByName("GameInstance") as MyGameInstance;

GameInstance.TestDelegate = Test;