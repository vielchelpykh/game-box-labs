import "./App.css";
import Header from "./components/Header/Header";
import LeftPanel from "./components/LeftPanel/LeftPanel";
import CenterPanel from "./components/CenterPanel/CenterPanel";
import RightPanel from "./components/RightPanel/RightPanel";
import Footer from "./components/Footer/Footer";

function App() {
  return (
    <div className="app">
      <header className="header">
        <Header />
      </header>

      <div className="leftPanel">
        <LeftPanel />
      </div>
      <div className="centerPanel">
        <CenterPanel />
      </div>
      <div className="rightPanel">
        <RightPanel />
      </div>
      <div className="footer">
        <Footer />
      </div>
    </div>
  );
}

export default App;
