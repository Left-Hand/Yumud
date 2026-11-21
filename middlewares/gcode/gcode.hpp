#pragma once

#include "core/string/conv/strconv.hpp"
#include "core/string/utils/split_iter.hpp"
#include "core/utils/result.hpp"

namespace ymd::gcode{


enum class [[nodiscard]] GcodeParseError:uint8_t{
    NoLetterFounded,
    NoStringSegmentFounded,
    NoMajorNumber,
    NoMinorNumber,
    MajorNumberOverflow,
    MinorNumberOverflow,
    UnknownHeadLetter,
    NoMnemonicFounded,
    EmptyArg,
    InvalidMnemonic,
    InvalidArgumentLetter
};

DEF_DERIVE_DEBUG(GcodeParseError)

DEF_ERROR_WITH_KINDS(Error, GcodeParseError, strconv::ParseNumericError)

template<typename T = void>
using IResult = Result<T, Error>;   

struct [[nodiscard]] Mnemonic final{
    enum class [[nodiscard]] Kind:uint8_t {
        General,
        Miscellaneous,
        ProgramNumber,
        ToolChange,
    };

    DEF_FRIEND_DERIVE_DEBUG(Kind);

    [[nodiscard]] static constexpr Option<Mnemonic> try_from_letter(const char letter){
        switch(letter){
            case 'G':
                return Some(Mnemonic{Kind::General});
            case 'M':
                return Some(Mnemonic{Kind::Miscellaneous});
            case 'T':
                return Some(Mnemonic{Kind::ToolChange});
            case 'N':
                return Some(Mnemonic{Kind::ProgramNumber});
        }
        return None;
    }

    template<char letter>
    [[nodiscard]] static consteval Mnemonic from_letter(){
        return try_from_letter(letter).unwrap();
    }


    [[nodiscard]] static constexpr bool is_letter_valid(const char letter){
        switch(letter){
            case 'G':
            case 'M':
            case 'T':
            case 'N':
                return true;
            default: 
                return false;
        }
    }

    constexpr Mnemonic(const Kind kind):
        kind_(kind){;}

    [[nodiscard]] constexpr bool operator==(const Mnemonic & other) const noexcept {
        return kind_ == other.kind_;
    }

    [[nodiscard]] constexpr bool operator==(const Kind kind) const noexcept {
        return kind_ == kind;
    }

    [[nodiscard]] constexpr Kind kind() const noexcept {
        return kind_;
    }

    [[nodiscard]] constexpr char to_letter() const noexcept {
        switch(kind_){
            case Kind::General:
                return 'G';
            case Kind::Miscellaneous:
                return 'M';
            case Kind::ProgramNumber:
                return 'P';
            case Kind::ToolChange:
                return 'T';
        }
        //anyone can't reach here
        __builtin_unreachable();
    }

    constexpr Mnemonic(const Mnemonic & other) = default; 
    constexpr Mnemonic(Mnemonic && other) = default; 
private:
    Kind kind_;
public:
    using enum Kind;

    friend OutputStream & operator<<(OutputStream & os, const Mnemonic self){
        return os << self.kind();
    }
};

struct [[nodiscard]] TextSourceLocation final{
    uint8_t start;    // Starting column
    uint8_t end;      // Ending column  
    uint16_t line;    // Line number
    
    friend OutputStream& operator<<(OutputStream& os, const TextSourceLocation self) {
        return os << os.brackets<'('>() 
            << self.start << os.splitter()
            << self.end << os.splitter()
            << self.line
            << os.brackets<')'>();
    }
};


struct GcodeValue{
    using Self = GcodeValue;

    static constexpr uint16_t DIGIT_MAX = std::numeric_limits<uint16_t>::max();

    struct [[nodiscard]] Specifiers final{
        uint8_t has_dot:1;
        uint8_t has_trunc_part:1;
        uint8_t has_fract_part:1;
        uint8_t is_negative:1;
        uint8_t num_fract_digits:4;
        char existing_sign;

        static constexpr Specifiers from_default(){
            return std::bit_cast<Specifiers>(uint16_t(0));
        }
    };



    uint16_t trunc_part_;
    uint32_t fract_part_;
    Specifiers specifiers_;

    constexpr uint32_t unsigned_digit() const noexcept {
        return static_cast<uint32_t>(trunc_part_);
    }

    constexpr uint32_t signed_digit() const noexcept {
        auto temp = static_cast<int32_t>(trunc_part_);
        if(specifiers_.existing_sign == '-') return -temp;
        return temp;
    }

    constexpr Option<uint32_t> frac() const noexcept {
        if(not specifiers_.has_fract_part) return None;
        return Some(static_cast<uint32_t>(trunc_part_));
    }


    template<size_t NUM_Q, typename D>
    constexpr math::fixed<NUM_Q, D> to_fixed() const noexcept {
        constexpr size_t TABLE_LEN = std::size(str::POW10_TABLE);

        constexpr std::array<uint64_t, TABLE_LEN> TABLE = []{
            std::array<uint64_t, TABLE_LEN> ret;
            for(size_t i = 0; i < TABLE_LEN; i++){
                ret[i] = static_cast<uint64_t>(uint64_t(1ull << (NUM_Q + 32u)) / str::POW10_TABLE[i]);
            }
            return ret;
        }();

        using T = math::fixed<NUM_Q, D>;
        const int32_t trunc_part = static_cast<int32_t>(signed_digit());
        const size_t num_fract_digits = static_cast<size_t>(specifiers_.num_fract_digits);
		auto conv_ret = [&](const T unsigned_ret) -> T{
			if constexpr(std::is_unsigned_v<T>){
				return unsigned_ret;
			}else{
				if(trunc_part < 0) return -unsigned_ret;
				return unsigned_ret;
			}
		};
		
		if (num_fract_digits == 0){
			return static_cast<T>(conv_ret(trunc_part));
		}else{

			const T frac = [&] -> T{
				return T::from_bits(
					static_cast<D>((uint64_t(fract_part_) * TABLE[num_fract_digits]) >> 32)
				);
			}();

			return conv_ret(frac + static_cast<T>(trunc_part));
		}
    };

    template<typename T>
    constexpr T to_numeric() const noexcept {
        if constexpr(tmp::is_fixedpoint_v<T>){
            static constexpr size_t Q_NUM = tmp::fixedpoint_qnum_v<T>;
            return to_fixed<
                Q_NUM, 
                tmp::fixedpoint_underlying_type_t<T>
            >();
        }else{
            return void();
        }
    }

    static constexpr Result<GcodeValue, Error> try_from_str(const StringView str){
        using namespace strconv;

		if (str.length() == 0) {	
			return Err(ParseNumericError::EmptyString);
		}

		uint64_t trunc_part = 0;
		uint64_t fract_part = 0;
		uint8_t num_fract_digits = 0;

		Specifiers specifiers = Specifiers::from_default();
		
		for(size_t ind = 0; ind < str.length(); ind++) {
			const char chr = str[ind];
			
			switch (chr) {
				case '\0':
					return Err(ParseNumericError::InvalidNullTerminator);
				case '0' ... '9':{

					const uint8_t digit = chr - '0';
					
					constexpr uint64_t MAX_INT_NUM = static_cast<uint64_t>(std::numeric_limits<uint32_t>::max());
					if(specifiers.existing_sign == '\0'){
						//如果还未找到符号就已经找到数字 那么已经隐含说明带有正号了
						specifiers.existing_sign = '+';
					}

					if (specifiers.has_dot == false) {
						specifiers.has_trunc_part = true;
						trunc_part = trunc_part * 10u + digit;
						// Check integer part overflow
						if (trunc_part > MAX_INT_NUM) {
							return Err(ParseNumericError::TruncOverflow);
						}
					} else {
						specifiers.has_fract_part = true;
						fract_part = fract_part * 10u + digit;
						// Check fractional part overflow
						if (fract_part > MAX_INT_NUM) {
							return Err(ParseNumericError::FractOverflow);
						}

						if(num_fract_digits < std::size(str::POW10_TABLE)){
							num_fract_digits++;
						}else{
							return Err(ParseNumericError::FractToolong);
						}
					}
					break;
				}

				case '+':
				case '-':{
					if(specifiers.existing_sign != '\0'){
						if(chr == '-') return Err(ParseNumericError::MultiplyNegative);
						else return Err(ParseNumericError::MultiplyPositive);
					}
					specifiers.existing_sign = chr;
					break;
				}
				case '.':  // Handle decimal dot
					if (specifiers.has_dot) [[unlikely]]
						return Err(ParseNumericError::MultipleDot);  // Multiple decimal dots
					specifiers.has_dot = true;
					break;
				case 'a' ... 'z':
					return Err(ParseNumericError::UnexpectedAlpha);
				case 'A' ... 'Z':
					return Err(ParseNumericError::UnexpectedAlpha);
				case ' ':
					return Err(ParseNumericError::UnexpectedSpace);
				default:  // Invalid characters
					return Err(ParseNumericError::UnexpectedChar);
			}

		}

		if(specifiers.has_dot){
			//有小数点的情况不能没有小数部分
			if((specifiers.has_fract_part == false)) [[unlikely]]
				return Err(ParseNumericError::NoFracPart);
		}else{
			if (specifiers.has_trunc_part == false) [[unlikely]]
				return Err(ParseNumericError::NoDigitPart);  // 符号位和小数点之间没有有效数字
		}


        specifiers.num_fract_digits = num_fract_digits;


		return Ok(Self{
			.trunc_part_ = static_cast<uint16_t>(trunc_part),
			.fract_part_ = static_cast<uint32_t>(fract_part),
			.specifiers_ = specifiers,
		});

    };

    friend OutputStream & operator << (OutputStream & os, const Self & self) noexcept {
        os << self.signed_digit();
        if(self.specifiers_.has_fract_part){
            os << '.' << self.fract_part_;
        }
        return os;
    }
};

struct [[nodiscard]] GcodeWord final{
    using Self = GcodeWord;

    char letter;
    GcodeValue value;

    [[nodiscard]] static constexpr bool is_letter_valid(const char letter){
        switch(letter){
            case 'X':
            case 'Y':
            case 'F':
                return true;

            case 'G':
            case 'M':
            case 'P':
            case 'T':
                return true;

            default: 
                return false;
        }
    }

    static constexpr Result<GcodeWord, Error> try_from_str(const StringView str){
    
        const char letter = str[0];
        // if (Mnemonic::is_letter_valid(letter))
        //     continue;
        if (!GcodeWord::is_letter_valid(letter)) {
            // Invalid letter (e.g., "@100") -> return Error
            return Err(GcodeParseError::InvalidArgumentLetter);
        }

        // Parse value (skip letter)
        const auto value_str = StringView(std::next(str.begin()), str.end());


        return Ok(Self{
            .letter = letter,
            .value = ({
                const auto res = GcodeValue::try_from_str(value_str);
                if(res.is_err()) return Err(res.unwrap_err());
                res.unwrap();
            })
        });

    } 

    friend OutputStream & operator << (OutputStream & os, const GcodeWord & self){
        return os << os.brackets<'('>() 
            << self.letter << os.splitter()
            << self.value << os.brackets<')'>();
    }
};


struct [[nodiscard]] GcodeWordsIter final{
    constexpr explicit GcodeWordsIter(StringView line)
        : arg_str_iter_(line, ' ') {}

    [[nodiscard]] constexpr bool has_next() const noexcept {
        // No more arguments -> return None
        return arg_str_iter_.has_next();
    }

    constexpr IResult<GcodeWord> next() {
        if(not (arg_str_iter_.has_next())){
            __builtin_trap();
        }

        const auto token_str = arg_str_iter_.next();
        if (token_str.length() == 0) return Err(GcodeParseError::EmptyArg); // Skip empty tokens (e.g., multiple spaces)

        return GcodeWord::try_from_str(token_str);

    }

private:
    StringSplitIter arg_str_iter_;
};


namespace details{
constexpr IResult<StringView> query_value_str(const StringView line_str, const char letter) {
    auto value_position = ({
        const auto may_index = line_str.find(letter);
        if(may_index.is_none()) 
            return Err(GcodeParseError::NoLetterFounded);
        may_index.unwrap();
    });

    auto iter = StringSplitIter(
        line_str.substr(value_position).unwrap(), ' '
    );

    if(not iter.has_next()) 
        return Err(GcodeParseError::NoStringSegmentFounded);
    return Ok(iter.next());
}

template<typename T, typename FnMap>
constexpr IResult<T> query_tmp(const StringView line_str, const char letter, FnMap && fn) {
    if(const auto either_str = query_value_str(line_str, letter);
        either_str.is_err()) return Err(either_str.unwrap_err());
    else 
        return std::forward<FnMap>(fn)(either_str.unwrap());
    // return query_value_str(line_str, letter).and_then(std::move(fn));
}
}

struct [[nodiscard]] GcodeLine final{
    StringView line_str;

    constexpr IResult<Mnemonic> query_mnemonic() const noexcept {
        if(line_str.length() == 0) 
            return Err(GcodeParseError::NoMnemonicFounded);

        const auto may_mnemoic = Mnemonic::try_from_letter(line_str[0]);
        if(may_mnemoic.is_none()) 
            return Err(GcodeParseError::InvalidMnemonic);
        return Ok(may_mnemoic.unwrap());
    }

    constexpr IResult<uint16_t> query_major(const Mnemonic mnemoic) const noexcept {
        return details::query_tmp<uint16_t>(line_str, mnemoic.to_letter(), 
        [](const StringView str) -> Result<uint16_t, Error>{
            const auto res = (strconv::FstrDump::parse(str.substr(1).unwrap()));
            if(res.is_err()) return Err(res.unwrap_err());
            const auto dump = res.unwrap();
            if(dump.trunc_part > std::numeric_limits<uint16_t>::max())
                return Err(GcodeParseError::MajorNumberOverflow);
            return Ok(uint16_t(dump.trunc_part));
        });
    };

    constexpr IResult<uint16_t> query_minor(const Mnemonic mnemoic) const noexcept {
        return details::query_tmp<uint16_t>(line_str, mnemoic.to_letter(), 
        [](const StringView str) -> Result<uint16_t, Error>{
            const auto res = (strconv::FstrDump::parse(str.substr(1).unwrap()));
            if(res.is_err()) return Err(res.unwrap_err());
            const auto dump = res.unwrap();
            if(dump.num_fract_digits == 0) return Err(GcodeParseError::NoMinorNumber);
            if(dump.fract_part > std::numeric_limits<uint16_t>::max())
                return Err(GcodeParseError::MinorNumberOverflow);
            return Ok(uint16_t(dump.fract_part));
        });
    };

    constexpr IResult<iq16> query_arg_value(const char letter) const noexcept {
        return details::query_tmp<iq16>(line_str, letter, [](const StringView str) -> IResult<iq16>{
            const auto res = (strconv::defmt_from_str<iq16>(str.substr(1).unwrap()));
            if(res.is_err()) return Err(res.unwrap_err());
            return Ok(res.unwrap());
        });
    }
};

struct [[nodiscard]] GcodeScriptLine final{
    StringView str;
    static constexpr char SPLIT_CHAR = ';';

    [[nodiscard]] constexpr Option<StringView> comment() const noexcept {
        const auto comment_begin_it = std::find(str.begin(), str.end(), SPLIT_CHAR);
        if(comment_begin_it == str.end()) return None;
        return Some(StringView(comment_begin_it, str.end()));
    }


    [[nodiscard]] constexpr Option<StringView> code() const noexcept {
        if(str.begin() == str.end()) return None;
        const auto comment_begin_it = std::find(str.begin(), str.end(), SPLIT_CHAR);
        if(comment_begin_it == str.end()) return None;
        if(comment_begin_it == str.begin()) return None;
        auto code_str = StringView(str.begin(), comment_begin_it);
        code_str = code_str.trim();
        if(code_str.length() == 0) return None;
        return Some(code_str);
    }

};

}
