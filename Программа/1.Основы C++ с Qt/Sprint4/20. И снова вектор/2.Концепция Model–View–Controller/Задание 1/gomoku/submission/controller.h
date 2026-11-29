#pragma once

#ifdef PRAC_TESTS
#include "../tests/model.h"
#include "../tests/view.h"
#else
#include "model.h"
#include "view.h"
#endif

class Controller {
public:
    Controller(){
        auto start = [this](size_t size_x,size_t size_y){
            model_.Reset(size_x,size_y);
            view_.SetupField(size_x,size_y);
            UpdateStatus();
        };

        auto move = [this](size_t pos_x,size_t pos_y){
            Symbol tmp = model_.DoMove(pos_x,pos_y);
            if(tmp == Symbol::kEmpty){
                return;
            }
            view_.UpdateCell(pos_x,pos_y,::ToQString(tmp));
            UpdateStatus();
        };

        view_.SetNewgameCallback(start);
        view_.SetMoveCallback(move);

        start(3, 3);
        view_.show();
    }

    void UpdateStatus (){
        auto winner = model_.GetWinner();

        if(winner ==std::nullopt){
            Symbol nextPlayer = model_.GetNextPlayer();
            view_.SetStatus("Ход игрока "+ ToQString(nextPlayer));
            view_.SetStatusStyle("black", false);
        } else if (winner.value()==Symbol::kEmpty){
            view_.SetStatus("Ничья");
            view_.SetStatusStyle("red",true);
        } else{
            Symbol player = winner.value();
            view_.SetStatus("Выиграл " + ToQString(player));
            view_.SetStatusStyle("green",true);
            auto winVect = model_.GetWinnerPath();
            for (const auto& [x, y] : winVect) {
                view_.SetCellStyle(x, y, "green", true);
            }
        }
    }
private:
    Model model_;
    View view_;
};
