

#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<string>

class BaseJudger {
public:
    BaseJudger(size_t time_limit, size_t memory_limit, const char *answer) 
        : time_limit_(time_limit), memory_limit_(memory_limit), score_(0) {
        if (answer != nullptr) {
            answer_ = new char[strlen(answer) + 1];
            strcpy(answer_, answer);
        } else {
            answer_ = nullptr;
        }
    }

    virtual void Submit(size_t time, size_t memory, const char *output) = 0;

    size_t GetScore() const { return score_; }

    virtual ~BaseJudger() {
        if (answer_ != nullptr) {
            delete[] answer_;
            answer_ = nullptr;
        }
    };

protected:
    char *answer_;
    const size_t time_limit_;
    const size_t memory_limit_;
    size_t score_;

    virtual bool CheckAnswer(const char *output) const {
        // the output must equal to the answer
        return strcmp(answer_, output) == 0;
    }
};

class OIJudger : public BaseJudger {
private:
    bool has_submitted_;

public:
    OIJudger(size_t time_limit, size_t memory_limit, const char *answer)
        : BaseJudger(time_limit, memory_limit, answer), has_submitted_(false) {}

    void Submit(size_t time, size_t memory, const char *output) override {
        // If already submitted, score becomes 0
        if (has_submitted_) {
            score_ = 0;
            return;
        }
        
        has_submitted_ = true;
        
        // Check if within limits
        if (time > time_limit_ || memory > memory_limit_) {
            score_ = 0;
            return;
        }
        
        // Check answer with trailing spaces ignored
        if (CheckAnswerOI(output)) {
            score_ = 100;
        } else {
            score_ = 0;
        }
    }

private:
    bool CheckAnswerOI(const char *output) const {
        if (output == nullptr || answer_ == nullptr) {
            return output == answer_;
        }
        
        std::string output_str(output);
        std::string answer_str(answer_);
        
        // Remove trailing spaces from each line
        size_t pos1 = 0, pos2 = 0;
        size_t len1 = output_str.length(), len2 = answer_str.length();
        
        while (pos1 < len1 || pos2 < len2) {
            // Extract next line from output
            size_t end1 = output_str.find('\n', pos1);
            if (end1 == std::string::npos) end1 = len1;
            std::string line1 = output_str.substr(pos1, end1 - pos1);
            
            // Remove trailing spaces from line1
            size_t last1 = line1.find_last_not_of(' ');
            if (last1 != std::string::npos) {
                line1 = line1.substr(0, last1 + 1);
            }
            
            // Extract next line from answer
            size_t end2 = answer_str.find('\n', pos2);
            if (end2 == std::string::npos) end2 = len2;
            std::string line2 = answer_str.substr(pos2, end2 - pos2);
            
            // Remove trailing spaces from line2
            size_t last2 = line2.find_last_not_of(' ');
            if (last2 != std::string::npos) {
                line2 = line2.substr(0, last2 + 1);
            }
            
            // Compare lines
            if (line1 != line2) {
                return false;
            }
            
            // Move to next line
            pos1 = (end1 == len1) ? len1 : end1 + 1;
            pos2 = (end2 == len2) ? len2 : end2 + 1;
            
            // If one string has more lines than the other
            if ((pos1 == len1) != (pos2 == len2)) {
                return false;
            }
        }
        
        return true;
    }
};

class ICPCJudger : public BaseJudger {
public:
    ICPCJudger(size_t time_limit, size_t memory_limit, const char *answer)
        : BaseJudger(time_limit, memory_limit, answer) {}

    void Submit(size_t time, size_t memory, const char *output) override {
        // Check if within limits and answer is correct
        if (time <= time_limit_ && memory <= memory_limit_ && CheckAnswer(output)) {
            score_ = 100;
        }
        // Otherwise, keep the current score (can take maximum over multiple submissions)
    }
};

class SpacialJudger : public BaseJudger {
private:
    const size_t full_score_time_;
    const size_t full_score_memory_;

public:
    SpacialJudger(size_t time_limit, size_t memory_limit, size_t full_score_time, 
                  size_t full_score_memory, const char *answer)
        : BaseJudger(time_limit, memory_limit, answer), 
          full_score_time_(full_score_time), full_score_memory_(full_score_memory) {}

    void Submit(size_t time, size_t memory, const char *output) override {
        // First check if answer is correct
        if (!CheckAnswer(output)) {
            // Keep current score
            return;
        }
        
        // Calculate time score
        size_t time_score;
        if (time <= full_score_time_) {
            time_score = 100;
        } else if (time >= time_limit_) {
            time_score = 0;
        } else {
            // Linear interpolation
            time_score = (size_t)(100.0 * (time_limit_ - time) / (time_limit_ - full_score_time_));
        }
        
        // Calculate memory score
        size_t memory_score;
        if (memory <= full_score_memory_) {
            memory_score = 100;
        } else if (memory >= memory_limit_) {
            memory_score = 0;
        } else {
            // Linear interpolation
            memory_score = (size_t)(100.0 * (memory_limit_ - memory) / (memory_limit_ - full_score_memory_));
        }
        
        // Final score is floor(time_score * memory_score / 100)
        size_t final_score = (time_score * memory_score) / 100;
        
        // Take maximum score over multiple submissions
        if (final_score > score_) {
            score_ = final_score;
        }
    }
};

