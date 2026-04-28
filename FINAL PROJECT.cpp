//PLAGIARISM DETECTOR

#include <iostream>
using namespace std;

const int max_len = 1000;
const int table_size = 100;
const int queue_capacity = 10;
const int max_alert = 50;
const int max_pairs = 100;

int get_length(char str[]) {
	int len = 0;
	while (str[len] != '\0') len++;
	return len;
}

void copy_text(char dest[], char src[]) {
	int i = 0;
	while (src[i] != '\0') {
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
}

int generate_hash(char text[]) {
	int hash = 0, base = 31, multiplier = 1;
	for (int i = 0; text[i] != '\0'; i++) {
		hash = (hash + (text[i] - 'a' + 1) * multiplier) % table_size;
		multiplier = (multiplier * base) % table_size;
	}
	return hash;
}

struct record {
	int uid;
	char text[max_len];
	record* link;
};

class answer_map {
	record* buckets[table_size];
public:
	answer_map() {
		for (int i = 0; i < table_size; i++) buckets[i] = nullptr;
	}

	void add(int uid, char text[]) {
		int idx = generate_hash(text);
		record* node = new record;
		node->uid = uid;
		copy_text(node->text, text);
		node->link = buckets[idx];
		buckets[idx] = node;
	}

	void show() {
		for (int i = 0; i < table_size; i++) {
			record* p = buckets[i];
			while (p != nullptr) {
				cout << "student id: " << p->uid << " | answer: ";
				int j = 0;
				while (p->text[j] != '\0') {
					cout << p->text[j];
					j++;
				}
				cout << endl;
				p = p->link;
			}
		}
	}
};

class submission_queue {
	int ids[queue_capacity];
	char texts[queue_capacity][max_len];
	int start, end, total;
public:
	submission_queue() { start = 0; end = -1; total = 0; }

	void push(int id, char txt[]) {
		if (total == queue_capacity) {
			start = (start + 1) % queue_capacity;
			total--;
		}
		end = (end + 1) % queue_capacity;
		ids[end] = id;
		copy_text(texts[end], txt);
		total++;
	}

	int count() { return total; }

	void fetch(int idx, int& id, char txt[]) {
		int pos = (start + idx);
		while (pos >= queue_capacity) pos -= queue_capacity;
		id = ids[pos];
		copy_text(txt, texts[pos]);
	}
};

class history_stack {
	int top;
	int stack_ids[10];
	char stack_texts[10][max_len];
public:
	history_stack() { top = -1; }

	void record(int id, char txt[]) {
		if (top < 9) {
			top++;
			stack_ids[top] = id;
			copy_text(stack_texts[top], txt);
		}
	}

	void undo(int& id, char txt[]) {
		if (top >= 0) {
			id = stack_ids[top];
			copy_text(txt, stack_texts[top]);
			top--;
		}
	}
};

struct node {
	int sid;
	node* left;
	node* right;
};

class id_tree {
	node* root;

	node* add(node* curr, int val) {
		if (!curr) {
			node* temp = new node;
			temp->sid = val;
			temp->left = nullptr;
			temp->right = nullptr;
			return temp;
		}
		if (val < curr->sid) curr->left = add(curr->left, val);
		else if (val > curr->sid) curr->right = add(curr->right, val);
		return curr;
	}

	void traverse(node* n) {
		if (n != nullptr) {
			traverse(n->left);
			cout << n->sid << " ";
			traverse(n->right);
		}
	}

public:
	id_tree() { root = nullptr; }
	void add(int val) { root = add(root, val); }
	void show_sorted() {
		cout << "\nsorted student ids (bst in-order): ";
		traverse(root);
		cout << endl;
	}
};

struct duplicate_alert {
	int id1;
	int id2;
	int percent;
};

class alert_priority {
	duplicate_alert logs[max_alert];
	int size;
public:
	alert_priority() { size = 0; }

	void add(duplicate_alert a) {
		int i = size - 1;
		while (i >= 0 && logs[i].percent < a.percent) {
			logs[i + 1] = logs[i];
			i--;
		}
		logs[i + 1] = a;
		size++;
	}

	void show() {
		if (size == 0) cout << "no plagiarism alerts\n";
		for (int i = 0; i < size; i++) {
			cout << "alert: student " << logs[i].id1 << " and student " << logs[i].id2
				<< " have similarity " << logs[i].percent << "%" << endl;
		}
	}
};

int compare_text(char a[], char b[], bool case_sensitive) {
	int len1 = get_length(a);
	int len2 = get_length(b);
	int match = 0;
	int len_min;

	if (len1 < len2) len_min = len1;
	else len_min = len2;

	for (int i = 0; i < len_min; i++) {
		char ch1 = a[i];
		char ch2 = b[i];

		if (!case_sensitive) {
			if (ch1 >= 'A' && ch1 <= 'Z') ch1 += 32;
			if (ch2 >= 'A' && ch2 <= 'Z') ch2 += 32;
		}

		if (ch1 == ch2) match++;
	}

	int len_max;
	if (len1 > len2) len_max = len1;
	else len_max = len2;

	int result = (match * 100) / len_max;
	return result;
}

void get_input(char input[]) {
	char ch;
	int idx = 0;
	cin.ignore();
	while (true) {
		cin.get(ch);
		if (ch == '~') break;
		if (idx < max_len - 1) {
			input[idx++] = ch;
		}
	}
	input[idx] = '\0';
}

struct match_pair {
	int sid1;
	int sid2;
	int rate;
};

int main() {
	answer_map store;
	submission_queue history;
	alert_priority alerts;
	history_stack trail;
	id_tree index;
	match_pair matched[max_pairs];
	int total_pairs = 0;

	bool is_case_sensitive;
	char choice;
	cout << "enable case-sensitive comparison (y/n): ";
	cin >> choice;
	is_case_sensitive = false;
	if (choice == 'y') is_case_sensitive = true;
	else if (choice == 'Y') is_case_sensitive = true;

	int students;
	cout << "enter number of students: ";
	cin >> students;

	for (int i = 0; i < students; i++) {
		int sid;
		char text[max_len];
		cout << "\nenter student id: ";
		cin >> sid;
		cout << "enter answer (end with ~): ";
		get_input(text);

		store.add(sid, text);
		history.push(sid, text);
		trail.record(sid, text);
		index.add(sid);

		for (int j = 0; j < history.count() - 1; j++) {
			int prev_id;
			char prev_text[max_len];
			history.fetch(j, prev_id, prev_text);
			if (sid != prev_id) {
				int match = compare_text(text, prev_text, is_case_sensitive);
				if (match >= 50) {
					if (match >= 75)
						cout << "strong plagiarism alert: student " << sid << " and student "
						<< prev_id << " (" << match << "% similar)\n";
					else
						cout << "moderate similarity warning: student " << sid << " and student "
						<< prev_id << " (" << match << "% similar)\n";

					matched[total_pairs].sid1 = sid;
					matched[total_pairs].sid2 = prev_id;
					matched[total_pairs].rate = match;
					total_pairs++;

					duplicate_alert al;
					al.id1 = sid;
					al.id2 = prev_id;
					al.percent = match;
					alerts.add(al);
				}
			}
		}
	}

	cout << "\nsimilar submission pairs:\n";
	for (int i = 0; i < total_pairs; i++) {
		cout << "student " << matched[i].sid1 << "  student " << matched[i].sid2
			<< " : similarity = " << matched[i].rate << "%\n";
	}

	cout << "\npriority alerts:\n";
	alerts.show();

	cout << "\nall submissions:\n";
	store.show();

	index.show_sorted();

	int last_id;
	char last_ans[max_len];
	trail.undo(last_id, last_ans);
	cout << "\nundo last submission: id = " << last_id << ", answer = ";
	int i = 0;
	while (last_ans[i] != '\0') {
		cout << last_ans[i];
		i++;
	}
	cout << endl;

	return 0;
}
