void proc() {
	{
		std::ifstream ifs("../ignoreExe.txt");
		std::string str;
		while (std::getline(ifs,str)) {
			exeExc.emplace_back(str);
		}
	}

	for (const fs::directory_entry& e : fs::recursive_directory_iterator(argv[1])) {
		fs::path p = e.path();
		if (p.extension() != ".exe" || is_or(p.stem().string(),exeExc)) continue;
		
		createButton(p,label);
	}

}