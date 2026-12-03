#include <iostream>
#include <fstream>

int main() {
    std::string roygbv = "roygbv";

    std::string input = "yybboovybrybvvroyorobrbvyyvyobvbyooyryoybbbyyborybobrbyoyovbbrvybovybvroyyobbvrobbrovryvvbovybrvobbyyybovbyyyoyrobrroryrboboyrvyrbroyyvooroyooobyboovrbbbbbovobbyroobrovyrvyrybobyybyybvovooovyvrorbvbvbyoyvbovrooyvvyovyyvrbvvyboyrbrvbrovbovrbvvoooryyvvoooybyyvrryroybbbbovvrrbvboobvobvvvvooobvbyrovovboooyorrbvrvoooybyyvoovobbyvooybybbovrobbvrbboyybvbobvvyvvbrbybobybbrvvbbvbvyoobovvyboboyobboovoooboyoobbvobbbybbooyyovyyvovbvoyvrooyorobrbobboyobrybrooovyyrrboovbbbvryyorboyyyboyybbvbbvvrbrobyoooyovooyybooooybvobbbobvoyyrrobybvbybboybybybyyobovyorbobbvvvvbvrvvoyovovobvvoobyryrrvyybyvoyooyyoboyyvyoobvrrrvrybbrbbvbbyyvoyooyvobvbrvbobryrvobvvvooyvoryybbbbyroryoooybbvbrvrbvooroyoboobyvobvvvyybyvoroobyoyboooybrorbrbrrvbvoybrvovooyyoobbvbvvbvoovvbyborvovborbbbbbrbvbybovyyryvobrbyvyvbvryvrboybororobybybbbooybvbbvboyrbbbryboyvvybvbvyvvovybyyoyrrbrbvryovvbybovvobbvoyoobyoyvoyoybbybvbybyyobyorvvobybovvyvbroyororbybvvbyrbboyrovoyobbbb";
    //std::string input = "roygbvroygbvroygbv";
    char curr = 'r';
    char next = 'r';
    int distance = 0;

    while(input.length() > 0) {
        curr = next;
        int curr_index = roygbv.find(curr);
        for(int i = 6; i > 0; i--) {
            char best_next_char = roygbv[(i+curr_index)%6];
            std::size_t pos = input.find(best_next_char);
            if (pos != std::string::npos) {
                input.erase(pos, 1);
                next = best_next_char;
                distance += i;
                break;
            }
        }
    }




    std::cout << "Distance: " << distance << std::endl;
}