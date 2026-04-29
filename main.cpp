#include <iostream>
#include <vector>
#include <algorithm> 
#include <random>
#include <cctype> 
#include <cstdlib>

struct Card {
    int rank;     // 2-14, where J=11, Q=12, K=13, A=14
    char suit;    // 'C', 'D', 'H', 'S' 
}; 

Card parse_card(const std::string& s) {
    Card c; 

    // Parse suit from last character
    std::string suit_char = s.substr(s.size() - 3); // NOTE: Unicode suits are 3 bytes
    if (suit_char == "♧") c.suit = 'C'; 
    else if (suit_char == "♢") c.suit = 'D';
    else if (suit_char == "♡") c.suit = 'H'; 
    else if (suit_char == "♤") c.suit = 'S'; 

    // Parse rank from everything before the suit
    std::string rank_str = s.substr(0, s.size() - 3); 
    if (rank_str == "J") c.rank = 11; 
    else if (rank_str == "Q") c.rank = 12;
    else if (rank_str == "K") c.rank = 13;
    else if (rank_str == "A") c.rank = 14; 
    else c.rank = std::stoi(rank_str);    // "2"-"10"

    return c; 
}

std::vector<std::string> init_deck() {
    std::vector<std::string> deck = {"2♧", "3♧", "4♧", "5♧",
        "6♧", "7♧", "8♧", "9♧", "10♧", "J♧", "Q♧", "K♧", "A♧",
        "2♢", "3♢", "4♢", "5♢", "6♢", "7♢", "8♢", "9♢", "10♢", 
        "J♢", "Q♢", "K♢", "A♢", "2♡", "3♡", "4♡", "5♡", "6♡", 
        "7♡", "8♡", "9♡", "10♡", "J♡", "Q♡", "K♡", "A♡", "2♤",
        "3♤", "4♤", "5♤", "6♤", "7♤", "8♤", "9♤", "10♤", "J♤", "Q♤",
        "K♤", "A♤"}; 
    return deck; 
}

void play_sound(const std::string& name) {
    system(("afplay /System/Library/Sounds/" + name + ".aiff &").c_str());
}

void shuffle_deck(std::vector<std::string>& deck, std::mt19937& g) {
    std::shuffle(deck.begin(), deck.end(), g); 
}

void draw_hand(const std::vector<std::string>& deck, 
    std::vector<Card>& hand) {
    for (int i = 0; i < 5; i++)
        hand[i] = parse_card(deck[i]); 
}

std::string card_to_string(const Card& c) {
    std::string rank_str; 
    if (c.rank == 11) rank_str = "J";
    else if (c.rank == 12) rank_str = "Q";
    else if (c.rank == 13) rank_str = "K";
    else if (c.rank == 14) rank_str = "A";
    else rank_str = std::to_string(c.rank); 

    std::string suit_str;
    if (c.suit == 'C') suit_str = "♧";
    else if (c.suit == 'D') suit_str = "♢";
    else if (c.suit == 'H') suit_str = "♡";
    else if (c.suit == 'S') suit_str = "♤"; 

    return rank_str + suit_str; 
}

void display_hand(const std::vector<Card>& hand) {
    for (const Card& card : hand)
        std::cout << card_to_string(card) << ' '; 
    std::cout << '\n'; 
}

void score_hand(std::vector<Card>& hand, int& player_credits) {
    /*
    Scores: 
    Royal Flush - 800, Straight Flush - 50, Four of a kind - 25, 
    Full House - 9, Flush - 6, Straight - 4, Three of a kind - 3,
    Two Pair - 2, Pair of Jacks - 1, All Others - 0
    */
    // Sort by rank ascending
    std::sort(hand.begin(), hand.end(),
        [](const Card& a, const Card& b) {
            return a.rank < b.rank;}); 
    
    // Build rank frequency map: freq[rank] = count
    int freq[15] = {0};    // index 0-1 unused, 2-14 map to ranks
    for (const Card& c : hand)
        freq[c.rank]++;
    
    // Collect frequency values for pattern matching
    std::vector<int> counts; 
    for (int i = 2; i <= 14; i++)
        if (freq[i] > 0) counts.push_back(freq[i]);
    std::sort(counts.begin(), counts.end());    // ex. {1,1,3} = three of a kind

    // Check flush and straight
    bool flush = (hand[0].suit == hand[1].suit && hand [1].suit == hand[2].suit
        && hand[2].suit == hand[3].suit && hand[3].suit == hand[4].suit);
    bool straight = (counts.size() == 5 && hand[4].rank - hand[0].rank == 4);

    // Score in priority order
    if (flush && straight && hand[4].rank == 14 && hand[3].rank == 13) {
        play_sound("Hero"); 
        std::cout << "ROYAL FLUSH!!!\n"; 
        player_credits += 800;    // Royal Flush
    }
    else if (flush && straight) {
        play_sound("Hero"); 
        std::cout << "Straight Flush!!\n"; 
        player_credits += 50;     // Straight Flush
    }
    else if (counts == std::vector<int>{1,4}) {
        play_sound("Hero"); 
        std::cout << "Four of a Kind!\n"; 
        player_credits += 25;     // Four of a Kind
    }
    else if (counts == std::vector<int>{2,3}) {
        play_sound("Glass"); 
        std::cout << "Full House\n"; 
        player_credits += 9;      // Full House
    }
    else if (flush) {
        play_sound("Glass"); 
        std::cout << "Flush\n"; 
        player_credits += 6;      // Flush
    }
    else if (straight) {
        play_sound("Glass"); 
        std::cout << "Straight\n";
        player_credits += 4;      // Straight
    }
    else if (counts == std::vector<int>{1,1,3}) {
        play_sound("Glass");
        std::cout << "Three of a Kind\n";
        player_credits += 3;      // Three of a Kind
    }
    else if (counts == std::vector<int>{1,2,2}) {
        play_sound("Glass");
        std::cout << "Two Pair\n"; 
        player_credits += 2;      // Two Pair
    }
    else if (counts == std::vector<int>{1,1,1,2} &&
        (freq[11]==2 || freq[12]==2 || freq[13]==2 || freq[14]==2)) {
        play_sound("Glass");
        std::cout << "Jacks or Better\n"; 
        player_credits++;         // Jacks or Better
    }
    else {
        play_sound("Basso"); 
        std::cout << "Brick\n"; 
    }    
}

void prompt_player(const int player_credits, bool& game_loop) {
    char choice; 
    std::cout << "Credits: " << player_credits << '\n'; 
    std::cout << "Play Again? (Y/N)\n"; 
    std::cin >> choice; 
    choice = std::tolower(choice); 
    if (choice == 'y') {
        return; 
    } else if (choice == 'n') {
        std::cout << "Thanks for Playing!\n";
        play_sound("Submarine"); 
        game_loop = false; 
        return; 
    } else {
        std::cout << "Invalid choice. (Y or N)\n"; 
        prompt_player(player_credits, game_loop); 
    }
}

int main() {
    std::random_device rd;    // Get a random seed from hardware
    std::mt19937 g(rd());     // Init a Mersenne Twister with the seed
    
    bool game_loop = true; 
    int player_credits = 10;   // Starting player credits
    std::vector<Card> hand(5); 

    // Populate the deck
    std::vector<std::string> deck = init_deck();   

    // Shuffle the deck
    shuffle_deck(deck, g); 
    
    // Game loop
    while(game_loop) {
        // Clear the screen
        std::system("clear");  
        if (player_credits <= 0) {
            std::cout << "Out of credits... Game Over! Thanks for playing!\n"; 
            play_sound("Submarine"); 
            return 0; 
        } 
        deck = init_deck(); 
        shuffle_deck(deck, g); 
        player_credits--; 
        draw_hand(deck, hand);
        display_hand(hand); 
        score_hand(hand, player_credits); 
        prompt_player(player_credits, game_loop); 
    }
    return 0; 
}