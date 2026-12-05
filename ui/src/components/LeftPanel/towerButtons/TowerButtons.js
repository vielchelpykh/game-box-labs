import Add from "./Add";
import RemoveLast from "./RemoveLast";
import InspectLast from "./InspectLast";
import ReplaceLast from "./ReplaceLast";
import ClearTower from "./ClearTower";
import styles from "./towerButtons.module.css";

function TowerButtons() {
  return (
    <div className={styles.container}>
      <Add />
      <RemoveLast />
      <InspectLast />
      <ReplaceLast />
      <ClearTower />
    </div>
  );
}

export default TowerButtons;
