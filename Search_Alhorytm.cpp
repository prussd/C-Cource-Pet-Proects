#include <stdio.h>
#include <string.h>
#include <stdarg.h>

enum {name_length=50, total_links=50, max_path_station=100};

typedef struct tag_station {
    char name[name_length];                 // название станции метро
    struct tag_station* links[total_links]; // связи станции метро с другими соседними станциями
    short count_links;                      // общее количество связей
    char fl_reserved;                       // зарезервированная переменная (полезна при реализации алгоритма поиска маршрута)
} STATION;

void set_station_links(STATION* st, int count_links, ...)
{
    va_list(arg);
    va_start(arg, count_links);

    for(int i = 0; i < count_links; i++){
        st->links[i] = va_arg(arg, STATION*);
    }
    
    va_end(arg);
}

void fill_fv(STATION* from_izn, STATION* from, STATION* to, STATION* pred)
{
    from_izn->fl_reserved = 0;

    from ->fl_reserved = pred->fl_reserved+1;

    if(strcmp(from->name, to->name) != 0){
        for(int i = 0; i < from->count_links; i++){
            if( (from->links[i]->fl_reserved==0 || from->links[i]->fl_reserved > from->fl_reserved+1 || (from->links[i]->fl_reserved != 0 && strcmp(from->links[i]->name, to->name) == 0)) && strcmp(pred->name, from->links[i]->name) != 0){
                fill_fv(from_izn, from->links[i], to, from);
            }
        }
    }

    else{
        for(int i = 0; i < to->count_links; i++){
            if(to->links[i]->fl_reserved + 1 < to->fl_reserved && (to->links[i]->fl_reserved != 0 || (to->links[i]->fl_reserved == 0 && strcmp(to->links[i]->name, pred->name)==0) ) ){
                to->fl_reserved = to->links[i]->fl_reserved + 1;

            }
        }
    }

}

void ochist_fv(STATION st[])
{
    for(int i = 0; i < 10; i++)
        st[i].fl_reserved = 0;
}

void find_path(STATION* from, STATION* to, STATION *path[], int* count_st)
{
    if(*count_st == 0){
        for(int i = 0; i < from->count_links; i++){
            fill_fv(from, from->links[i], to, from);
        }
    }

    if(strcmp(to->name, from->name) == 0){
        path[0] = from;
        *count_st+=1;
    }
    else{
        int min_fl = 100;
        for(int i = 0; i < to->count_links; i++){
            min_fl = (to->links[i]->fl_reserved < min_fl) ? to->links[i]->fl_reserved : min_fl;

        }
        
        for(int i = 0; i < to->count_links; i++){
            if(min_fl == to->links[i]->fl_reserved){
                *count_st+=1;
                path[to->fl_reserved] = to;
                find_path(from, to->links[i], path, count_st);
            }
        }

    }

}

int main(void)
{
    STATION st[10] = {
        {"St #1", .count_links=2, .fl_reserved=0},
        {"St #2", .count_links=3, .fl_reserved=0},
        {"St #3", .count_links=2, .fl_reserved=0},
        {"St #4", .count_links=2, .fl_reserved=0},
        {"St #5", .count_links=2, .fl_reserved=0},
        {"St #6", .count_links=4, .fl_reserved=0},
        {"St #7", .count_links=2, .fl_reserved=0},
        {"St #8", .count_links=2, .fl_reserved=0},
        {"St #9", .count_links=4, .fl_reserved=0},
        {"St #10", .count_links=1, .fl_reserved=0},
    };

    // здесь описывайте связи между станциями метро
    set_station_links(&st[0], st[0].count_links, &st[1], &st[2]);

    set_station_links(&st[1], st[1].count_links, &st[0], &st[3], &st[4]);

    set_station_links(&st[2], st[2].count_links, &st[0], &st[5]);

    set_station_links(&st[3], st[3].count_links, &st[1], &st[5]);

    set_station_links(&st[4], st[4].count_links, &st[1], &st[7]);

    set_station_links(&st[5], st[5].count_links, &st[2], &st[3], &st[6], &st[8]);

    set_station_links(&st[6], st[6].count_links, &st[5], &st[8]);

    set_station_links(&st[7], st[7].count_links, &st[4], &st[8]);

    set_station_links(&st[8], st[8].count_links, &st[5], &st[6], &st[7], &st[9]);

    set_station_links(&st[9], st[9].count_links, &st[8]);
    return 0;
}