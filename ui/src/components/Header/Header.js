import styles from "./Header.module.css";
import logo from "../../images/logo.svg";

function Header() {
  return (
    <div className={styles.header}>
      <div className={styles.headerLogo}>
        <img src={logo} alt="logo" />
        <h1>TOWER LAB</h1>
      </div>
      <span>v1.0.0</span>
    </div>
  );
}

export default Header;
