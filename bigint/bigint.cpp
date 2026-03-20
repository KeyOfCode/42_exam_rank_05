#include "bigint.hpp"

bigint::bigint():str("0") {}

std::string reverse(const std::string& str){
	std::string revStr;
	for (size_t i = str.length(); i > 0; i--)
		revStr.push_back(str[i-1]);
	return revStr;

}

std::string itoa(unsigned int num)
{
	std::string res;
	while (num > 0)
	{
		res.push_back((num % 10) + '0');
		num /= 10;
	}
	return (reverse(res));
}

bigint::bigint(unsigned int num){
	this->str = itoa(num);
}

bigint::bigint(const bigint& source): str(source.str){}

bigint& bigint::operator=(const bigint& source)
{
	if (this == &source)
		return (*this);
	this->str = source.str;
	return (*this);
}

std::string bigint::getStr() const { return this->str; }


std::string addition(const bigint &obj1, const bigint &obj2)
{
	std::string str1 = reverse(obj1.getStr());
	std::string str2 = reverse(obj2.getStr());
	std::string result;

	size_t  len1 = str1.length();
	size_t  len2 = str2.length();

	if (len1 < len2)
		str1.append(len2 - len1, '0');
	else if (len2 < len1)
		str2.append(len1 - len2, '0');

	size_t len = str1.length();
	int carry = 0;
	for (size_t i = 0; i < len; i++)
	{
		int sum = (str1[i] - '0') + (str2[i] - '0') + carry;
		result.push_back((sum % 10) + '0');
		carry = sum / 10;
	}
	if (carry)
		result.push_back(carry + '0');
	
	return reverse(result);
}



bigint bigint::operator+(const bigint& other) const
{
	bigint temp(other);
	temp.str.clear();
	std::string result = addition(*this, other);
	temp.str = result;
	return temp;
}

bigint& bigint::operator+=(const bigint& other){
	*this = *this + other;
	return *this;
}


bigint& bigint::operator++(){
	*this = *this + bigint(1);
	return *this;
}

bigint bigint::operator++(int){
	bigint temp = *this;
	*this = *this + bigint(1);
	return temp;
}


bigint bigint::operator<<(unsigned int n) const{
	bigint temp = *this;
	temp.str.insert(temp.str.end(), n, '0');
	return temp;
}


bigint bigint::operator>>(unsigned int n) const
{
	bigint temp = *this;
	size_t len = temp.str.length();
	if (n >= len)
		temp.str = "0";
	else
		temp.str.erase(len - n, n);
	return (temp);
}


bigint& bigint::operator<<=(unsigned int n)
{
	*this = *this << n;
	return (*this);
}


bigint& bigint::operator>>=(unsigned int n)
{
	*this = *this >> n;
	return (*this);
}

unsigned int stringToUInt(std::string str)
{
	unsigned int res = 0;
	int exp = 1;
	size_t len = str.size();
	for (int i = len - 1; i >= 0; i--)
	{
		res +=(str[i] - '0') * exp;
		exp *= 10;
	}
	return (res);
}

bigint bigint::operator<<(const bigint& other) const
{
	bigint temp;
	temp = *this << stringToUInt(other.str);
	return (temp);
}

bigint bigint::operator>>(const bigint& other) const
{
	bigint temp;
	temp = *this >> stringToUInt(other.str);
	return (temp);
}


bigint& bigint::operator<<=(const bigint& other)
{
	*this = *this << stringToUInt(other.str);
	return (*this);
}

bigint& bigint::operator>>=(const bigint& other)
{
	*this = *this >> stringToUInt(other.str);
	return (*this);
}


bool bigint::operator==(const bigint& other) const
{
	if (this->getStr() == other.getStr())
		return (true);
	return(false);
}


bool bigint::operator!=(const bigint& other) const
{
	return (!(*this == other));
}


bool bigint::operator<(const bigint& other) const
{
	std::string str1 = this->str;
	std::string str2 = other.getStr();
	size_t len1 = str1.length();
	size_t len2 = str2.length();
	if (len1 != len2)
		return (len1 < len2);
	return (str1 < str2);
}

bool bigint::operator>(const bigint& other) const
{
	return (!(*this < other));
}

bool bigint::operator<=(const bigint& other) const
{
	return ((*this < other) || (*this == other));
}

bool bigint::operator>=(const bigint& other) const
{
	return ((*this > other) || (*this == other));
}

std::ostream& operator<<(std::ostream& output, const bigint& obj){
	output << obj.getStr();
	return (output);
}

