class Solution {
public:
    string reformatDate(string date) {
        // Split day, month, year
        stringstream ss(date);
        string dayS, monS, yearS;
        ss >> dayS >> monS >> yearS;
        
        // Remove suffix ("st","nd","rd","th")
        int day = stoi(dayS.substr(0, dayS.size() - 2));
        
        // Map month string to month number
        unordered_map<string, string> month = {
            {"Jan","01"}, {"Feb","02"}, {"Mar","03"},
            {"Apr","04"}, {"May","05"}, {"Jun","06"},
            {"Jul","07"}, {"Aug","08"}, {"Sep","09"},
            {"Oct","10"}, {"Nov","11"}, {"Dec","12"}
        };
        
        // Format day with leading zero
        string dd = (day < 10 ? "0" + to_string(day) : to_string(day));
        
        // Build result
        return yearS + "-" + month[monS] + "-" + dd;
    }
};
