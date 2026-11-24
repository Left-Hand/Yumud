#pragma once

#include "core/math/real.hpp"
#include "core/string/owned/heapless_string.hpp"
#include "core/container/heapless_vector.hpp"
#include "middlewares/repl/repl.hpp"
#include "core/string/utils/split_iter.hpp"
#include "core/utils/iter/foreach.hpp"

#include "core/string/view/string_view.hpp"
#include "core/utils/scope_guard.hpp"
namespace ymd::repl{



struct [[nodiscard]] LineInputSinker final{

    constexpr explicit LineInputSinker(const std::span<char> buf){
        buf_ = buf;
        ind_ = 0;
    }

    std::span<char> buf_;
    size_t ind_;

    struct [[nodiscard]] PollResult final{
        using Self = PollResult;
        bool is_end_of_line;
        bool is_full;

        static constexpr Self from_default(){
            return Self{
                .is_end_of_line = false, 
                .is_full = false
            };
        }
    };

    constexpr PollResult push_char(const char chr){
        PollResult res = PollResult::from_default();
        if(ind_ >=  buf_.size()){
            res.is_full = true;
            return res;
        }

        if(ind_ != 0 and is_terminator(chr)){
            res.is_end_of_line = true;
        }

        buf_[ind_] = chr;
        ind_++;

        return res;
    }

    [[nodiscard]] constexpr size_t capacity() const noexcept {
        return buf_.size();
    }

    constexpr StringView now_line(){
        return StringView{buf_.data(), ind_};
    } 

    constexpr void reset(){
        ind_ = 0;
    }

    constexpr StringView get_and_reset(){
        auto & self = *this;
        auto guard = make_scope_guard([&]{
            self.reset();
        });

        const auto line = now_line().trim();
        return line;
    }

private:
    static constexpr bool is_terminator(const char chr){
        return chr == '\r' || chr == '\n' || chr == '\0';
    }
};

static constexpr size_t MAX_TOKENS_PER_LINE = 12;
static constexpr size_t MAX_BYTES_PER_LINE = 64;

struct TokensProvider{
    std::span<const StringView> strings;
    size_t ind;

    static constexpr TokensProvider from(std::span<const StringView> strings){
        return {
            strings, 0
        };
    }

    constexpr bool has_next() const {return ind < strings.size();}
    constexpr StringView next(){return strings[ind++];}
};




struct [[nodiscard]] ReplServer final{
public:
    ReplServer(ReadCharProxy && is, WriteCharProxy && os) :
        is_(std::move(is)),
        os_(std::move(os)){;}

    template<typename T>
    void invoke(T && obj){
        if(not is_->available()) return;
        while(true){
            uint8_t byte;
            if(const auto len = is_->try_read_byte(byte);
                len == 0) break;
            const auto res = line_sinker_.push_char(static_cast<char>(byte));
            if(res.is_full) line_sinker_.reset();
            if(res.is_end_of_line){
                // DEBUG_PRINTLN(line_sinker_.dump_and_reset());
                auto line = line_sinker_.get_and_reset();
                auto iter = StringSplitIter(line, ' ') | foreach([](StringView token){ 
                    return token.trim();
                });
                const auto strs = [&]{
                    HeaplessVector<StringView, MAX_TOKENS_PER_LINE> ret;
                    while(iter.has_next()){
                        if(ret.append(iter.next()).is_err()) break; 
                    }
                    return ret;
                }();

                const auto resp_res = respond(obj, strs);
                if(echo_en_){
                    os_.prints(StringView(">>="), resp_res);
                }
        

            }
        }
    }

    void enable_echo(Enable echo_en){ echo_en_ = (echo_en == EN); }
// private:
public:
    ReadCharProxy is_;
    OutputStreamByRoute os_;


    std::array<char, MAX_BYTES_PER_LINE> line_buffer_;
    LineInputSinker line_sinker_ = LineInputSinker{std::span(line_buffer_)};

    bool echo_en_ = false;

    template<typename T>
    auto respond(T && obj, const std::span<const StringView> strs){
        const auto guard = os_.create_guard();
        if(echo_en_){
            os_.build_config()
                .force_sync(EN)
                .finalize();

            os_ << StringView("<<= ") << strs;
            os_ << StringView("\r\n----\r\n");
        }


        return [&]{
            if(!this->echo_en_){
                // DummyOutputStream dos{};
                DummyReceiver dos{};

                return script::visit(obj, dos, TokensProvider::from(strs));
            }else{
                auto t_guard = make_scope_guard([&]{
                    os_ << StringView("\r\n----\r\n");
                });
                
                return script::visit(obj, os_, TokensProvider::from(strs));
            }
        }();
    }

    struct DummyReceiver{
        template<typename T>
        DummyReceiver & operator <<([[maybe_unused]] T && arg){
            //do nothing
            return *this;
        }

        template<typename ... Args>
        void println([[maybe_unused]] Args && ... args){
            
        }
    };
};
}
