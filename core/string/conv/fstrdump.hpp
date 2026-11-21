#pragma once

#include "prelude.hpp"


#include "core/utils/Errno.hpp"
#include "core/utils/Result.hpp"


#include "core/string/view/string_view.hpp"

namespace ymd::strconv{

struct alignas(4) [[nodiscard]] FstrDump final{
	//整数部分的数值 eg: "12.34" => 12
	uint32_t trunc_part;

	//小数部分的数值 eg: "12.34" => 34
	uint32_t fract_part;
	
	//小数部分的位数 eg: "12.34" => 2
	uint8_t num_fract_digits;

	//是否为负数
	bool is_negative;



	struct [[nodiscard]] alignas(4) ParsingStatus final{
		using Self = ParsingStatus;

		char existing_sign;
		bool has_dot;
		bool has_trunc_part;
		bool has_fract_part;

		static constexpr Self from_default(){
			return std::bit_cast<Self>(uint32_t(0));
		}

	};


	static constexpr ParseNumericResult<FstrDump> parse(const StringView str) {
		if (str.length() == 0) {	
			return Err(ParseNumericError::EmptyString);
		}

		uint64_t trunc_part = 0;
		uint64_t fract_part = 0;
		uint8_t num_fract_digits = 0;

		ParsingStatus status = ParsingStatus::from_default();
		
		for(size_t ind = 0; ind < str.length(); ind++) {
			const char chr = str[ind];
			
			switch (chr) {
				case '\0':
					return Err(ParseNumericError::InvalidNullTerminator);
				case '0' ... '9':{

					const uint8_t digit = chr - '0';
					
					constexpr uint64_t MAX_INT_NUM = static_cast<uint64_t>(std::numeric_limits<uint32_t>::max());
					if(status.existing_sign == '\0'){
						//如果还未找到符号就已经找到数字 那么已经隐含说明带有正号了
						status.existing_sign = '+';
					}

					if (status.has_dot == false) {
						status.has_trunc_part = true;
						trunc_part = trunc_part * 10u + digit;
						// Check integer part overflow
						if (trunc_part > MAX_INT_NUM) {
							return Err(ParseNumericError::TruncOverflow);
						}
					} else {
						status.has_fract_part = true;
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
					if(status.existing_sign != '\0'){
						if(chr == '-') return Err(ParseNumericError::MultiplyNegative);
						else return Err(ParseNumericError::MultiplyPositive);
					}
					status.existing_sign = chr;
					break;
				}
				case '.':  // Handle decimal dot
					if (status.has_dot) [[unlikely]]
						return Err(ParseNumericError::MultipleDot);  // Multiple decimal dots
					status.has_dot = true;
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

		if(status.has_dot){
			//有小数点的情况不能没有小数部分
			if((status.has_fract_part == false)) [[unlikely]]
				return Err(ParseNumericError::NoFracPart);
		}else{
			if (status.has_trunc_part == false) [[unlikely]]
				return Err(ParseNumericError::NoDigitPart);  // 符号位和小数点之间没有有效数字
		}


		return Ok(FstrDump{
			.trunc_part = static_cast<uint32_t>(trunc_part),
			.fract_part = static_cast<uint32_t>(fract_part),
			.num_fract_digits = num_fract_digits,
			.is_negative = bool(status.existing_sign == '-')
		});
	}

	friend OutputStream & operator<<(OutputStream & os, const FstrDump & dump) {
		return os << dump.trunc_part << os.splitter() 
			<< dump.fract_part << os.splitter() 
			<< dump.is_negative << os.splitter() 
			<< dump.num_fract_digits
		;
	}
};

}