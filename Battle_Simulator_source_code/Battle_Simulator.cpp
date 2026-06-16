#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int HEROES = 3;
const int ENEMIES = 5;
const int ITEMS = 3;
const int DIFFICULTIES = 4;

const char* heroName[HEROES] = {"Warrior", "Mage", "Archer"};
int heroHP[HEROES]       = {120, 90, 100};
int heroAttack[HEROES]   = {18, 14, 16};
int heroSpecial[HEROES]  = {28, 32, 30};
int heroHeal[HEROES]     = {20, 28, 22};

const char* enemyName[ENEMIES] = {"Bandit", "Goblin", "Wolf", "Orc", "Dark Lord"};
int enemyHP[ENEMIES]       = {60, 75, 85, 100, 120};
int enemyAttack[ENEMIES]   = {10, 12, 14, 16, 18};

const char* itemName[ITEMS] = {"Potion", "Bomb", "Shield"};
int itemCount[ITEMS] = {3, 2, 2};

const char* difficultyName[DIFFICULTIES] = {"Easy", "Medium", "Hard", "Insane"};
int difficultyHpBonus[DIFFICULTIES] = {0, 10, 20, 35};
int difficultyAttackBonus[DIFFICULTIES] = {0, 2, 4, 7};
int difficultyRestBonus[DIFFICULTIES] = {20, 10, 5, 0};

int getChoice(int low, int high)
{
    int choice;
    cin >> choice;
    while(cin.fail() || choice < low || choice > high)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a valid choice (" << low << "-" << high << "): ";
        cin >> choice;
    }
    return choice;
}

int randomDamage(int baseDamage)
{
    int extra = rand() % 6;   // 0 to 5
    int reduce = rand() % 4;  // 0 to 3
    int damage = baseDamage + extra - reduce;
    if(damage < 1)
    {
        damage = 1;
    }
    return damage;
}

void showLine()
{
    cout << "----------------------------------------" << endl;
}

void showTitle()
{
    showLine();
    cout << "        BATTLE SIMULATOR        " << endl;
    showLine();
}

int chooseDifficulty()
{
    cout << "Choose difficulty:" << endl;
    for(int i = 0; i < DIFFICULTIES; i++)
    {
        cout << i + 1 << ". " << difficultyName[i]
             << " (Enemy HP +" << difficultyHpBonus[i]
             << ", Enemy ATK +" << difficultyAttackBonus[i]
             << ", Rest Bonus: " << difficultyRestBonus[i] << ")" << endl;
    }

    cout << "Enter your choice: ";
    int difficultyChoice = getChoice(1, DIFFICULTIES) - 1;
    cout << "You selected: " << difficultyName[difficultyChoice] << endl;
    showLine();
    return difficultyChoice;
}

void chooseHero(int &selectedHero, int &playerHP, int &playerMaxHP, int &playerAttack, int &playerSpecial, int &playerHeal)
{
    cout << "Choose your character:" << endl;
    for(int i = 0; i < HEROES; i++)
    {
        cout << i + 1 << ". " << heroName[i]
             << "  (HP: " << heroHP[i]
             << ", Attack: " << heroAttack[i]
             << ", Special: " << heroSpecial[i]
             << ", Heal: " << heroHeal[i] << ")" << endl;
    }

    cout << "Enter your choice: ";
    selectedHero = getChoice(1, HEROES) - 1;

    playerMaxHP = heroHP[selectedHero];
    playerHP = playerMaxHP;
    playerAttack = heroAttack[selectedHero];
    playerSpecial = heroSpecial[selectedHero];
    playerHeal = heroHeal[selectedHero];

    cout << "You selected: " << heroName[selectedHero] << endl;
    cout << "Your battle begins!" << endl;
    showLine();
}

void showStatus(int playerHP, int playerMaxHP, int enemyHPNow, int enemyMaxHP,
                int potionCount, int bombCount, int shieldCount, int roundNo, int difficultyLevel)
{
    cout << "Difficulty: " << difficultyName[difficultyLevel] << endl;
    cout << "Round: " << roundNo << endl;
    cout << "Player HP: " << playerHP << "/" << playerMaxHP << endl;
    cout << "Enemy  HP: " << enemyHPNow << "/" << enemyMaxHP << endl;
    cout << "Inventory -> Potion:" << potionCount
         << " Bomb:" << bombCount
         << " Shield:" << shieldCount << endl;
    showLine();
}

void rewardAfterWin(int &potionCount, int &bombCount, int &shieldCount)
{
    potionCount = potionCount + 1;
    cout << "Reward: You received 1 Potion for winning the battle." << endl;

    if(bombCount < 3)
    {
        bombCount = bombCount + 1;
        cout << "Reward: You also received 1 Bomb." << endl;
    }

    if(shieldCount < 3)
    {
        shieldCount = shieldCount + 1;
        cout << "Reward: You also received 1 Shield." << endl;
    }

    showLine();
}

bool useInventory(int &playerHP, int playerMaxHP, int &enemyHPNow,
                  int &potionCount, int &bombCount, int &shieldCount,
                  int &defendBonus)
{
    cout << "Inventory Menu:" << endl;
    cout << "1. Potion (+25 HP)" << endl;
    cout << "2. Bomb (-20 enemy HP)" << endl;
    cout << "3. Shield (reduce next enemy damage)" << endl;
    cout << "4. Back" << endl;
    cout << "Choose item: ";

    int itemChoice = getChoice(1, 4);

    switch(itemChoice)
    {
        case 1:
            if(potionCount > 0)
            {
                playerHP = playerHP + 25;
                if(playerHP > playerMaxHP)
                {
                    playerHP = playerMaxHP;
                }
                potionCount = potionCount - 1;
                cout << "You used a Potion. HP restored." << endl;
            }
            else
            {
                cout << "No Potions left." << endl;
            }
            break;

        case 2:
            if(bombCount > 0)
            {
                enemyHPNow = enemyHPNow - 20;
                bombCount = bombCount - 1;
                cout << "You threw a Bomb. Enemy took damage." << endl;
            }
            else
            {
                cout << "No Bombs left." << endl;
            }
            break;

        case 3:
            if(shieldCount > 0)
            {
                defendBonus = defendBonus + 10;
                shieldCount = shieldCount - 1;
                cout << "Shield activated. You will take less damage." << endl;
            }
            else
            {
                cout << "No Shields left." << endl;
            }
            break;

        case 4:
            cout << "Back to battle." << endl;
            break;
    }

    return true;
}

bool battleEnemy(int enemyIndex, int playerAttackPower, int playerSpecialPower, int playerHealPower,
                 int &playerHP, int playerMaxHP,
                 int &potionCount, int &bombCount, int &shieldCount,
                 int difficultyLevel)
{
    int enemyMaxHP = enemyHP[enemyIndex] + difficultyHpBonus[difficultyLevel];
    int enemyAttackPower = enemyAttack[enemyIndex] + difficultyAttackBonus[difficultyLevel];
    int enemyHPNow = enemyMaxHP;
    int roundNo = 1;
    int defendBonus = 0;

    cout << "A wild " << enemyName[enemyIndex] << " appears!" << endl;
    showLine();

    while(playerHP > 0 && enemyHPNow > 0)
    {
        showStatus(playerHP, playerMaxHP, enemyHPNow, enemyMaxHP,
                   potionCount, bombCount, shieldCount, roundNo, difficultyLevel);

        cout << "Choose your action:" << endl;
        cout << "1. Attack" << endl;
        cout << "2. Special Move" << endl;
        cout << "3. Heal" << endl;
        cout << "4. Defend" << endl;
        cout << "5. Inventory" << endl;
        cout << "6. View Status" << endl;
        cout << "Enter your choice: ";

        int action = getChoice(1, 6);

        switch(action)
        {
            case 1:
            {
                int damage = randomDamage(playerAttackPower);
                enemyHPNow = enemyHPNow - damage;
                cout << "You attacked " << enemyName[enemyIndex] << " for "
                     << damage << " damage." << endl;
                break;
            }

            case 2:
            {
                int damage = randomDamage(playerSpecialPower);
                enemyHPNow = enemyHPNow - damage;
                cout << "Special move used! Damage dealt: " << damage << endl;
                break;
            }

            case 3:
            {
                int healAmount = randomDamage(playerHealPower);
                playerHP = playerHP + healAmount;
                if(playerHP > playerMaxHP)
                {
                    playerHP = playerMaxHP;
                }
                cout << "You healed for " << healAmount << " HP." << endl;
                break;
            }

            case 4:
                defendBonus = 8;
                cout << "You are defending this round." << endl;
                break;

            case 5:
                useInventory(playerHP, playerMaxHP, enemyHPNow, potionCount, bombCount, shieldCount, defendBonus);
                break;

            case 6:
                cout << "Player HP: " << playerHP << "/" << playerMaxHP << endl;
                cout << "Enemy HP : " << enemyHPNow << "/" << enemyMaxHP << endl;
                break;
        }

        if(enemyHPNow <= 0)
        {
            break;
        }

        int enemyDamage = randomDamage(enemyAttackPower) - defendBonus;
        if(enemyDamage < 1)
        {
            enemyDamage = 1;
        }

        cout << enemyName[enemyIndex] << " attacks you for " << enemyDamage << " damage." << endl;
        playerHP = playerHP - enemyDamage;

        if(defendBonus > 0)
        {
            defendBonus = 0;
        }

        if(playerHP < 0)
        {
            playerHP = 0;
        }

        roundNo = roundNo + 1;
        showLine();
    }

    if(playerHP <= 0)
    {
        cout << "You were defeated by " << enemyName[enemyIndex] << "." << endl;
        return false;
    }
    else
    {
        cout << "You defeated " << enemyName[enemyIndex] << "!" << endl;
        rewardAfterWin(potionCount, bombCount, shieldCount);
        return true;
    }
}

int main()
{
    srand((unsigned)time(0));

    showTitle();
    int difficultyLevel = chooseDifficulty();

    int selectedHero = 0;
    int playerHP = 0;
    int playerMaxHP = 0;
    int playerAttackPower = 0;
    int playerSpecialPower = 0;
    int playerHealPower = 0;

    int potionCount = itemCount[0];
    int bombCount = itemCount[1];
    int shieldCount = itemCount[2];

    int wins = 0;
    int losses = 0;

    cout << "Current difficulty: " << difficultyName[difficultyLevel] << endl;
    showLine();
    chooseHero(selectedHero, playerHP, playerMaxHP, playerAttackPower, playerSpecialPower, playerHealPower);

    for(int i = 0; i < ENEMIES; i++)
    {
        cout << "Stage " << i + 1 << " of " << ENEMIES << endl;
        bool result = battleEnemy(i, playerAttackPower, playerSpecialPower, playerHealPower,
                                  playerHP, playerMaxHP,
                                  potionCount, bombCount, shieldCount,
                                  difficultyLevel);

        if(result == true)
        {
            wins = wins + 1;
            cout << "Stage cleared!" << endl;
            showLine();

            if(i < ENEMIES - 1)
            {
                playerHP = playerHP + difficultyRestBonus[difficultyLevel];
                if(playerHP > playerMaxHP)
                {
                    playerHP = playerMaxHP;
                }
                cout << "Small rest bonus: You recovered "
                     << difficultyRestBonus[difficultyLevel]
                     << " HP before the next battle." << endl;
                showLine();
            }
        }
        else
        {
            losses = losses + 1;
            break;
        }
    }

    cout << endl;
    showLine();
    cout << "GAME OVER" << endl;
    cout << "Difficulty: " << difficultyName[difficultyLevel] << endl;
    cout << "Wins  : " << wins << endl;
    cout << "Losses: " << losses << endl;

    if(wins == ENEMIES)
    {
        cout << "You cleared all enemies. Champion ending!" << endl;
    }
    else if(wins >= 3)
    {
        cout << "Good result. You made it far in the battle arena." << endl;
    }
    else
    {
        cout << "Try again and use your inventory wisely." << endl;
    }

    showLine();
    return 0;
}
